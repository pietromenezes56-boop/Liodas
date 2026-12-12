@echo off
call "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist obj\libuv mkdir obj\libuv
if not exist obj\cli mkdir obj\cli
if not exist obj\module mkdir obj\module

set CFLAGS=/nologo /O2 /DNDEBUG /D_CRT_SECURE_NO_WARNINGS /c
set INCS=/I src\include /I src\vm /I src\optional /I cli /I module /I deps\libuv\include /I deps\libuv\src

cl %CFLAGS% %INCS% /Foobj\libuv\ deps\libuv\src\*.c || exit /b 1
cl %CFLAGS% %INCS% /Foobj\libuv\ deps\libuv\src\win\*.c || exit /b 1
cl %CFLAGS% %INCS% /Foobj\cli\ cli\main.c cli\vm.c cli\modules.c cli\path.c || exit /b 1
cl %CFLAGS% %INCS% /Foobj\module\ module\io.c module\os.c module\scheduler.c module\timer.c module\repl.c module\worker.c || exit /b 1

link /nologo /OUT:bin\wren.exe obj\libuv\*.obj obj\cli\*.obj obj\module\*.obj lib\wren.lib ^
  msvcrt.lib imm32.lib winmm.lib version.lib wldap32.lib ws2_32.lib psapi.lib iphlpapi.lib userenv.lib advapi32.lib user32.lib /OPT:NOREF
