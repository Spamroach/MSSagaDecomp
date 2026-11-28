# Brings a process's main window to the front and holds a key down long enough for a game polling the
# pad once per frame to see it (SendKeys taps are often shorter than one 16.7 ms frame).
# Usage: powershell -File tools\send_key.ps1 -ProcessId <pid> -Key Enter [-HoldMs 200] [-Repeat 1] [-GapMs 400]
# Keys follow the runtime's keyboard->pad map: Enter=Start, X/Space=Cross, C/Escape=Circle, Z=Square,
# V=Triangle, arrows/WASD=D-pad, Tab=Select.
param([int]$ProcessId, [string]$Key = 'Enter', [int]$HoldMs = 200, [int]$Repeat = 1, [int]$GapMs = 400)
Add-Type @"
using System;
using System.Runtime.InteropServices;
public static class KeySender {
    [DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
    [DllImport("user32.dll")] public static extern bool ShowWindow(IntPtr h, int cmd);
    [DllImport("user32.dll")] public static extern void keybd_event(byte vk, byte scan, uint flags, UIntPtr extra);
    [DllImport("user32.dll")] public static extern uint MapVirtualKey(uint code, uint mapType);
}
"@
$vk = @{ Enter = 0x0D; Space = 0x20; Escape = 0x1B; Tab = 0x09; Up = 0x26; Down = 0x28; Left = 0x25; Right = 0x27;
         X = 0x58; C = 0x43; Z = 0x5A; V = 0x56; W = 0x57; A = 0x41; S = 0x53; D = 0x44 }[$Key]
if (-not $vk) { throw "unknown key $Key" }
$h = (Get-Process -Id $ProcessId).MainWindowHandle
[KeySender]::ShowWindow($h, 9) | Out-Null
[KeySender]::SetForegroundWindow($h) | Out-Null
Start-Sleep -Milliseconds 300
$scan = [byte][KeySender]::MapVirtualKey($vk, 0)
$ext = if ($vk -in 0x25, 0x26, 0x27, 0x28) { 1 } else { 0 }
for ($i = 0; $i -lt $Repeat; $i++) {
    [KeySender]::keybd_event([byte]$vk, $scan, $ext, [UIntPtr]::Zero)
    Start-Sleep -Milliseconds $HoldMs
    [KeySender]::keybd_event([byte]$vk, $scan, (2 -bor $ext), [UIntPtr]::Zero)
    if ($i -lt $Repeat - 1) { Start-Sleep -Milliseconds $GapMs }
}
"sent $Key x$Repeat to pid $ProcessId"
