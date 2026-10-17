@echo off
setlocal
if not exist build\owdl_v0.exe call build.bat
if errorlevel 1 exit /b %errorlevel%
build\owdl_v0.exe
exit /b %errorlevel%
