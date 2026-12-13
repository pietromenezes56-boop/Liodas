@echo off
set "VCVARS=C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
if not exist "%VCVARS%" (
  for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find VC\Auxiliary\Build\vcvars64.bat`) do set "VCVARS=%%i"
)
call "%VCVARS%" >nul
set CFLAGS=/nologo /O2 /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /c
set INCS=/I src\include /I src\vm /I src\optional /I test
if not exist obj\test mkdir obj\test
cl %CFLAGS% %INCS% /Foobj\test\ test\main.c test\test.c test\api\*.c || exit /b 1
link /nologo /OUT:bin\liodas_test.exe obj\test\*.obj obj\vm\*.obj obj\optional\*.obj ^
  msvcrt.lib imm32.lib winmm.lib version.lib wldap32.lib ws2_32.lib psapi.lib iphlpapi.lib userenv.lib advapi32.lib user32.lib
