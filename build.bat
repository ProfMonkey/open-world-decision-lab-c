@echo off
setlocal
if not exist build mkdir build
if not exist output mkdir output
gcc -std=c11 -Wall -Wextra -pedantic -Iinclude src\model.c src\environment.c src\probe.c src\planner.c src\agents.c src\metrics.c src\csv_writer.c src\main.c -o build\owdl_v0.exe
if errorlevel 1 exit /b %errorlevel%
echo Built build\owdl_v0.exe
