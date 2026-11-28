# Captures the client area of a process's main window to a PNG (for checking what mssaga.exe draws).
# PrintWindow returns black for the game's OpenGL window, so this copies the window's area from the
# screen instead, with guards so nothing else ends up in the image: the window is restored if
# minimized, brought to the front, and the capture is refused unless it is then the foreground window.
# Usage: powershell -File tools\capture_window.ps1 -ProcessId <pid> -OutFile <png>
param([int]$ProcessId, [string]$OutFile)
Add-Type -AssemblyName System.Drawing
Add-Type @"
using System;
using System.Runtime.InteropServices;
public static class Win32Capture {
    [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
    [StructLayout(LayoutKind.Sequential)] public struct POINT { public int X, Y; }
    [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h, out RECT r);
    [DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr h, ref POINT p);
    [DllImport("user32.dll")] public static extern bool IsIconic(IntPtr h);
    [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr h, int cmd);
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
    [DllImport("user32.dll")] public static extern IntPtr GetForegroundWindow();
    [DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
}
"@
[Win32Capture]::SetProcessDPIAware() | Out-Null
$h = (Get-Process -Id $ProcessId).MainWindowHandle
if ($h -eq [IntPtr]::Zero) { throw "process $ProcessId has no main window" }
if ([Win32Capture]::IsIconic($h)) { [Win32Capture]::ShowWindow($h, 9) | Out-Null }
[Win32Capture]::SetForegroundWindow($h) | Out-Null
Start-Sleep -Milliseconds 400
if ([Win32Capture]::IsIconic($h) -or [Win32Capture]::GetForegroundWindow() -ne $h) {
    throw "game window is not the foreground window; not capturing (would include other windows)"
}
$r = New-Object Win32Capture+RECT
[Win32Capture]::GetClientRect($h, [ref]$r) | Out-Null
$pt = New-Object Win32Capture+POINT
[Win32Capture]::ClientToScreen($h, [ref]$pt) | Out-Null
$w = $r.Right - $r.Left; $hh = $r.Bottom - $r.Top
if ($w -le 0 -or $hh -le 0) { throw "window has an empty client area" }
$bmp = New-Object System.Drawing.Bitmap $w, $hh
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.CopyFromScreen($pt.X, $pt.Y, 0, 0, (New-Object System.Drawing.Size $w, $hh))
$bmp.Save($OutFile, [System.Drawing.Imaging.ImageFormat]::Png)
$g.Dispose(); $bmp.Dispose()
"saved ${w}x${hh} -> $OutFile"
