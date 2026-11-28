@echo off
rem Usage: decompile.bat <out.c> ref:0xADDR fn:Name at:0xADDR ...   (runs on the existing ghidra_project, no re-analysis)
setlocal
for %%I in ("%~dp0..\..") do set "ROOT=%%~fI"
set "JAVA_HOME=%ROOT%\external\jdk-25.0.5+8"
set "PATH=%JAVA_HOME%\bin;%PATH%"
call "%ROOT%\external\ghidra_12.2_PUBLIC\support\analyzeHeadless.bat" "%ROOT%\ghidra_project" MSSaga -process SLUS_212.70 -noanalysis -readOnly -scriptPath "%ROOT%\tools\ghidra" -postScript DecompileRefs.java %*
