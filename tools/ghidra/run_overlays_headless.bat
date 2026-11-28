@echo off
rem Imports every relocated overlay ELF (extracted\overlays\*.elf) into ghidra_project\MSSaga_Overlays,
rem analyzes it, and exports a PS2Recomp TOML + function map per overlay into recomp\overlays\<tag>\.
setlocal enabledelayedexpansion
for %%I in ("%~dp0..\..") do set "ROOT=%%~fI"
set "JAVA_HOME=%ROOT%\external\jdk-25.0.5+8"
set "PATH=%JAVA_HOME%\bin;%PATH%"
for %%F in ("%ROOT%\extracted\overlays\*.elf") do (
  set "TAG=%%~nF"
  if not exist "%ROOT%\recomp\overlays\!TAG!" mkdir "%ROOT%\recomp\overlays\!TAG!"
  call "%ROOT%\external\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "%ROOT%\ghidra_project" MSSaga_Overlays ^
    -import "%%~fF" -overwrite -processor r5900:LE:32:default ^
    -scriptPath "%ROOT%\tools\ghidra" ^
    -postScript ExportPS2FunctionsHeadless.java "%ROOT%\recomp\overlays\!TAG!\!TAG!.toml" "%ROOT%\recomp\overlays\!TAG!\!TAG!_functions.csv" ^
    -log "%ROOT%\ghidra_project\overlay_!TAG!.log"
)
