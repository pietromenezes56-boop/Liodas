@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist obj\plugin mkdir obj\plugin

rem Builds native Wren plugins (.dll) that link against the Wren C API.
rem wren_host.lib is the import library generated when wren.exe is linked;
rem the plugin's wren* calls resolve to the host executable at runtime.

set CFLAGS=/nologo /O2 /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /MD /c
set INCS=/I src\include /I src\vm /I src\optional /I cli /I module

cl %CFLAGS% %INCS% /Foobj\plugin\ plugin\engine.c || exit /b 1
link /nologo /DLL /OUT:wren_modules\engine\engine.dll obj\plugin\engine.obj lib\wren_host.lib
