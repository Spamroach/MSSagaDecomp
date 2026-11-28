// Host sampling profiler for the EE game thread (diagnostics only).
// MSSAGA_SAMPLE="<startSec>-<endSec>" suspends the thread named "GameThread" about every 1 ms in
// that window (seconds since this sampler started, i.e. process start) and records its instruction
// pointer. At the end it writes "<module> <rva-hex> <count>" lines to MSSAGA_SAMPLE_OUT (default
// mssaga_samples.txt); tools/symbolize_samples.py maps them to functions with the linker map
// (mssaga.map, produced by /MAP).
// Kept free of runtime headers so <windows.h> does not collide with raylib.
#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <tlhelp32.h>
#include <timeapi.h>

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <thread>
#include <unordered_map>
#include <atomic>

namespace
{
    HANDLE findThreadByName(const wchar_t *name)
    {
        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (snapshot == INVALID_HANDLE_VALUE)
            return nullptr;
        THREADENTRY32 entry{};
        entry.dwSize = sizeof(entry);
        HANDLE found = nullptr;
        const DWORD pid = GetCurrentProcessId();
        for (BOOL ok = Thread32First(snapshot, &entry); ok && !found; ok = Thread32Next(snapshot, &entry))
        {
            if (entry.th32OwnerProcessID != pid)
                continue;
            HANDLE thread = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_LIMITED_INFORMATION,
                                       FALSE, entry.th32ThreadID);
            if (!thread)
                continue;
            PWSTR description = nullptr;
            if (SUCCEEDED(GetThreadDescription(thread, &description)) && description)
            {
                if (wcscmp(description, name) == 0)
                    found = thread;
                LocalFree(description);
            }
            if (found != thread)
                CloseHandle(thread);
        }
        CloseHandle(snapshot);
        return found;
    }

    struct Starter
    {
        Starter()
        {
            const char *spec = std::getenv("MSSAGA_SAMPLE");
            if (!spec)
                return;
            double startSec = 0.0, endSec = 0.0;
            if (std::sscanf(spec, "%lf-%lf", &startSec, &endSec) != 2 || endSec <= startSec)
                return;
            const char *outEnv = std::getenv("MSSAGA_SAMPLE_OUT");
            const std::string outPath = outEnv ? outEnv : "mssaga_samples.txt";
            std::thread([startSec, endSec, outPath]()
                        {
                            using clock = std::chrono::steady_clock;
                            const auto t0 = clock::now();
                            auto since = [t0]() { return std::chrono::duration<double>(clock::now() - t0).count(); };
                            while (since() < startSec)
                                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                            HANDLE thread = nullptr;
                            while (!thread && since() < endSec)
                            {
                                const char *want = std::getenv("MSSAGA_SAMPLE_THREAD");
                                std::wstring name = L"GameThread";
                                if (want)
                                    name.assign(want, want + std::strlen(want));
                                thread = findThreadByName(name.c_str());
                                if (!thread)
                                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                            }
                            if (!thread)
                                return;
                            std::unordered_map<DWORD64, uint32_t> hist;
                            std::unordered_map<std::string, uint32_t> stacks;
                            uint64_t total = 0;
                            timeBeginPeriod(1);
                            while (since() < endSec)
                            {
                                bool haveSample = false;
                                char sampleKey[160] = {};
                                DWORD64 sampleRip = 0;
                                if (SuspendThread(thread) != static_cast<DWORD>(-1))
                                {
                                    CONTEXT ctx{};
                                    ctx.ContextFlags = CONTEXT_FULL;
                                    if (GetThreadContext(thread, &ctx))
                                    {
                                        // Record the leaf RIP plus the first few return addresses in
                                        // the exe (a wait inside ntdll is attributed to its caller).
                                        DWORD64 chain[4] = {ctx.Rip, 0, 0, 0};
                                        int depth = 1;
                                        CONTEXT walk = ctx;
                                        for (int frame = 0; frame < 48 && depth < 4; ++frame)
                                        {
                                            DWORD64 imageBase = 0;
                                            PRUNTIME_FUNCTION fn = RtlLookupFunctionEntry(walk.Rip, &imageBase, nullptr);
                                            if (!fn)
                                            {
                                                if (frame != 0)
                                                    break; // only a leaf frame may lack unwind data
                                                walk.Rip = *reinterpret_cast<DWORD64 *>(walk.Rsp);
                                                walk.Rsp += 8;
                                            }
                                            else
                                            {
                                                PVOID handlerData = nullptr;
                                                DWORD64 establisher = 0;
                                                RtlVirtualUnwind(UNW_FLAG_NHANDLER, imageBase, walk.Rip, fn, &walk,
                                                                 &handlerData, &establisher, nullptr);
                                            }
                                            if (walk.Rip == 0)
                                                break;
                                            if (imageBase != 0 || true)
                                            {
                                                HMODULE m = nullptr;
                                                if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                                                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                                                       reinterpret_cast<LPCSTR>(walk.Rip), &m) &&
                                                    m == GetModuleHandleA(nullptr))
                                                    chain[depth++] = walk.Rip;
                                            }
                                        }
                                        const HMODULE exe = GetModuleHandleA(nullptr);
                                        char key[160];
                                        std::snprintf(key, sizeof(key), "%llx|%llx|%llx|%llx",
                                                      (unsigned long long)ctx.Rip,
                                                      (unsigned long long)(chain[1] ? chain[1] - (DWORD64)exe : 0),
                                                      (unsigned long long)(chain[2] ? chain[2] - (DWORD64)exe : 0),
                                                      (unsigned long long)(chain[3] ? chain[3] - (DWORD64)exe : 0));
                                        haveSample = true;
                                        std::memcpy(sampleKey, key, sizeof(sampleKey));
                                        sampleRip = ctx.Rip;
                                    }
                                    ResumeThread(thread);
                                    // Never allocate while the thread is suspended (it may hold the heap lock).
                                    if (haveSample)
                                    {
                                        ++stacks[sampleKey];
                                        ++hist[sampleRip];
                                        ++total;
                                    }
                                }
                                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                            }
                            timeEndPeriod(1);
                            // Aggregate by module + RVA.
                            std::map<std::pair<std::string, DWORD64>, uint32_t> byRva;
                            for (const auto &[rip, count] : hist)
                            {
                                HMODULE module = nullptr;
                                char name[MAX_PATH] = "?";
                                DWORD64 rva = rip;
                                if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                                       reinterpret_cast<LPCSTR>(rip), &module) && module)
                                {
                                    char path[MAX_PATH];
                                    if (GetModuleFileNameA(module, path, MAX_PATH))
                                    {
                                        const char *slash = std::strrchr(path, '\\');
                                        std::snprintf(name, sizeof(name), "%s", slash ? slash + 1 : path);
                                    }
                                    rva = rip - reinterpret_cast<DWORD64>(module);
                                }
                                byRva[{name, rva}] += count;
                            }
                            if (FILE *f = std::fopen(outPath.c_str(), "w"))
                            {
                                std::fprintf(f, "# samples=%llu window=%.1f-%.1f\n",
                                             static_cast<unsigned long long>(total), startSec, endSec);
                                for (const auto &[key, count] : byRva)
                                    std::fprintf(f, "%s %llx %u\n", key.first.c_str(),
                                                 static_cast<unsigned long long>(key.second), count);
                                for (const auto &[key, count] : stacks)
                                    std::fprintf(f, "stack %s %u\n", key.c_str(), count);
                                std::fclose(f);
                            }
                            std::printf("[sampler] %llu samples written to %s\n",
                                        static_cast<unsigned long long>(total), outPath.c_str());
                            std::fflush(stdout);
                        })
                .detach();
        }
    } g_starter;
}

// Hardware write watchpoint (diagnostics): MSSAGA_WATCH="<guestHexAddr>[:<startSec>]" arms debug register
// DR0 on the game thread for 8-byte writes to that EE RAM address once <startSec> has passed, and logs
// the host RIP of the first writes (symbolize with tools/symbolize_samples.py-style map lookup:
// "[watch] rva=..."). The RDRAM base comes from mssaga_autotest.cpp.
unsigned char *g_mssagaRdramBase = nullptr;
unsigned char *g_mssagaSprBase = nullptr;
namespace { volatile unsigned long long *g_watchHost = nullptr; }
namespace
{
    std::atomic<int> g_watchHits{0};
    DWORD g_watchThreadId = 0;

    LONG CALLBACK watchHandler(PEXCEPTION_POINTERS info)
    {
        if (info->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP || GetCurrentThreadId() != g_watchThreadId)
            return EXCEPTION_CONTINUE_SEARCH;
        CONTEXT *ctx = info->ContextRecord;
        if ((ctx->Dr6 & 0xFu) == 0u)
            return EXCEPTION_CONTINUE_SEARCH;
        const int hit = g_watchHits.fetch_add(1);
        if (hit < 64)
        {
            const DWORD64 exe = reinterpret_cast<DWORD64>(GetModuleHandleA(nullptr));
            // Walk up to 4 exe frames (the write itself may be inside the CRT's memcpy).
            DWORD64 frames[4] = {};
            int depth = 0;
            CONTEXT walk = *ctx;
            for (int frame = 0; frame < 32 && depth < 4; ++frame)
            {
                HMODULE m = nullptr;
                if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                                       reinterpret_cast<LPCSTR>(walk.Rip), &m) && m == reinterpret_cast<HMODULE>(exe))
                    frames[depth++] = walk.Rip - exe;
                DWORD64 imageBase = 0;
                PRUNTIME_FUNCTION fn = RtlLookupFunctionEntry(walk.Rip, &imageBase, nullptr);
                if (!fn)
                {
                    if (frame != 0)
                        break;
                    walk.Rip = *reinterpret_cast<DWORD64 *>(walk.Rsp);
                    walk.Rsp += 8;
                    continue;
                }
                PVOID handlerData = nullptr;
                DWORD64 establisher = 0;
                RtlVirtualUnwind(UNW_FLAG_NHANDLER, imageBase, walk.Rip, fn, &walk, &handlerData, &establisher, nullptr);
                if (walk.Rip == 0)
                    break;
            }
            const unsigned long long value = g_watchHost ? *g_watchHost : 0ull;
            std::fprintf(stderr, "[watch] value=%016llx hit=%d frames=%llx|%llx|%llx|%llx\n", value, hit,
                         static_cast<unsigned long long>(frames[0]), static_cast<unsigned long long>(frames[1]),
                         static_cast<unsigned long long>(frames[2]), static_cast<unsigned long long>(frames[3]));
        }
        ctx->Dr6 = 0;
        if (hit >= 64)
            ctx->Dr7 = 0; // disarm after enough hits
        return EXCEPTION_CONTINUE_EXECUTION;
    }

    struct WatchStarter
    {
        WatchStarter()
        {
            const char *spec = std::getenv("MSSAGA_WATCH");
            if (!spec)
                return;
            unsigned long long guest = std::strtoull(spec, nullptr, 16);
            double startSec = 0.0;
            if (const char *colon = std::strchr(spec, ':'))
                startSec = std::atof(colon + 1);
            std::thread([guest, startSec]()
                        {
                            const auto t0 = std::chrono::steady_clock::now();
                            while (std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() < startSec ||
                                   !g_mssagaRdramBase)
                                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                            HANDLE thread = nullptr;
                            while (!thread)
                            {
                                thread = findThreadByName(L"GameThread");
                                if (!thread)
                                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                            }
                            g_watchThreadId = GetThreadId(thread);
                            AddVectoredExceptionHandler(1, watchHandler);
                            HANDLE full = OpenThread(THREAD_ALL_ACCESS, FALSE, g_watchThreadId);
                            SuspendThread(full);
                            CONTEXT ctx{};
                            ctx.ContextFlags = CONTEXT_DEBUG_REGISTERS;
                            GetThreadContext(full, &ctx);
                            unsigned char *host = (guest >= 0x70000000ull && guest < 0x70004000ull && g_mssagaSprBase)
                                                      ? g_mssagaSprBase + (guest & 0x3FF8ull)
                                                      : g_mssagaRdramBase + (guest & 0x01FFFFF8ull);
                            g_watchHost = reinterpret_cast<volatile unsigned long long *>(host);
                            ctx.Dr0 = reinterpret_cast<DWORD64>(host);
                            // L0=1, RW0=01 (write), LEN0=10 (8 bytes)
                            ctx.Dr7 = (ctx.Dr7 & ~0xF0003ull) | 0x1ull | (0x1ull << 16) | (0x2ull << 18);
                            SetThreadContext(full, &ctx);
                            ResumeThread(full);
                            std::fprintf(stderr, "[watch] armed on guest 0x%llx (host %p)\n", guest, reinterpret_cast<void *>(ctx.Dr0));
                        })
                .detach();
        }
    } g_watchStarter;
}
#endif
