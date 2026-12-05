#include <windows.h>
#include <shobjidl.h>
#include <wrl/client.h>
#include <filesystem>
#include <stdexcept>
#include <system_error>
#include "resource.h"

namespace fs = std::filesystem;
using Microsoft::WRL::ComPtr;

static fs::path app_directory() {
    std::wstring path(32768, L'\0');
    auto size = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    if (!size || size >= path.size()) throw std::runtime_error("Cannot locate the launcher");
    path.resize(size);
    return fs::path(path).parent_path();
}

static void browse(HWND owner) {
    ComPtr<IFileOpenDialog> picker;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&picker))))
        throw std::runtime_error("Cannot open the Windows folder picker");
    DWORD flags;
    if (FAILED(picker->GetOptions(&flags)) ||
        FAILED(picker->SetOptions(flags | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM)))
        throw std::runtime_error("Cannot configure the folder picker");
    auto hr = picker->Show(owner);
    if (hr == HRESULT_FROM_WIN32(ERROR_CANCELLED)) return;
    ComPtr<IShellItem> item;
    PWSTR path = nullptr;
    if (FAILED(hr) || FAILED(picker->GetResult(&item)) || FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)))
        throw std::runtime_error("Cannot read the selected folder");
    SetDlgItemTextW(owner, IDC_DATA, path);
    CoTaskMemFree(path);
}

static INT_PTR CALLBACK dialog(HWND window, UINT msg, WPARAM command, LPARAM) {
    try {
        if (msg == WM_INITDIALOG) {
            // A developer checkout has disc_extracted above native/build/Release.
            for (auto dir = app_directory(); ; dir = dir.parent_path()) {
                if (fs::is_regular_file(dir / "disc_extracted/AFSLIST0.AFS")) {
                    SetDlgItemTextW(window, IDC_DATA, (dir / "disc_extracted").c_str());
                    break;
                }
                if (dir == dir.root_path()) break;
            }
            return TRUE;
        }
        if (msg != WM_COMMAND) return FALSE;
        switch (LOWORD(command)) {
        case IDCANCEL: EndDialog(window, 0); return TRUE;
        case IDC_BROWSE: browse(window); return TRUE;
        case IDC_MODS: {
            auto dir = app_directory() / "mods";
            fs::create_directories(dir / "afs");
            if (reinterpret_cast<INT_PTR>(ShellExecuteW(window, L"open", dir.c_str(), nullptr, nullptr, SW_SHOW)) <= 32)
                throw std::runtime_error("Cannot open the mods folder");
            return TRUE;
        }
        case IDOK: {
            std::wstring data(32768, L'\0');
            data.resize(GetDlgItemTextW(window, IDC_DATA, data.data(), static_cast<int>(data.size())));
            auto dir = fs::absolute(data);
            if (!fs::is_regular_file(dir / "SLUS_212.70") || !fs::is_regular_file(dir / "AFSLIST0.AFS"))
                throw std::runtime_error("Choose the extracted US disc folder containing SLUS_212.70 and AFSLIST0.AFS.");
            auto exe = app_directory() / "MSSagaPC.exe";
            // Append "." so a trailing directory separator cannot escape the closing quote.
            std::wstring cmd = L"\"" + exe.wstring() + L"\" --data \"" + (dir / L".").wstring() + L"\"";
            STARTUPINFOW si{sizeof(si)};
            PROCESS_INFORMATION pi{};
            if (!CreateProcessW(exe.c_str(), cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW,
                                nullptr, nullptr, &si, &pi))
                throw std::system_error(GetLastError(), std::system_category(), "Cannot start MSSagaPC");
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
            EndDialog(window, 0);
            return TRUE;
        }
        }
    } catch (const std::exception& e) {
        MessageBoxA(window, e.what(), "MS Saga launcher", MB_ICONERROR);
    }
    return FALSE;
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int) {
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 1;
    auto result = DialogBoxParamW(instance, MAKEINTRESOURCEW(IDD_LAUNCHER), nullptr, dialog, 0);
    CoUninitialize();
    return result == -1 ? 1 : 0;
}
