@echo off
setlocal
cd /d "%~dp0"
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >nul
python tools\make_payload.py || exit /b 1
if not exist dist mkdir dist
rc /nologo /fo build\setup.res src\setup.rc || exit /b 1
cl /nologo /EHsc /O2 /MT /DUNICODE /D_UNICODE /std:c++17 /utf-8 /W3 /I build src\main.cpp build\setup.res /Fo:build\ /Fe:dist\RE5ProjectVR-Setup.exe /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib shell32.lib ole32.lib bcrypt.lib advapi32.lib comctl32.lib shlwapi.lib uuid.lib || exit /b 1
echo built
