@echo off
rem Re-imports SLUS_212.70 into ghidra_project\MSSaga, applies SNR1 symbols, analyzes,
rem and exports the PS2Recomp config + function map into recomp\config\.
rem Run from anywhere; paths are relative to the repository root.
setlocal
for %%I in ("%~dp0..\..") do set "ROOT=%%~fI"
set "JAVA_HOME=%ROOT%\external\jdk-25.0.5+8"
set "PATH=%JAVA_HOME%\bin;%PATH%"
call "%ROOT%\external\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "%ROOT%\ghidra_project" MSSaga ^
  -import "%ROOT%\disc_extracted\SLUS_212.70" -overwrite -processor r5900:LE:32:default ^
  -scriptPath "%ROOT%\tools\ghidra" ^
  -preScript ApplyMSSagaSymbols.java "%ROOT%\analysis\main_symbols.txt" ^
  -postScript ExportPS2FunctionsHeadless.java "%ROOT%\recomp\config\mssaga.toml" "%ROOT%\recomp\config\mssaga_functions.csv" ^
  -log "%ROOT%\ghidra_project\headless.log"
