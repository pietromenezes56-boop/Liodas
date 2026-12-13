@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist obj\plugin_cpp mkdir obj\plugin_cpp
if not exist liodas_modules\engine_cpp mkdir liodas_modules\engine_cpp

rem Builds the C++ example plugin engine_cpp.dll.
rem liodas_host.lib resolves liodas* calls against liodas.exe at runtime.

set CFLAGS=/nologo /O2 /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /MD /TP /c
set INCS=/I src\include

cl %CFLAGS% %INCS% /Foobj\plugin_cpp\ plugin\engine_cpp.cpp || exit /b 1
link /nologo /DLL /OUT:liodas_modules\engine_cpp\engine_cpp.dll obj\plugin_cpp\engine_cpp.obj lib\liodas_host.lib
