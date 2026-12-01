@echo off
cd /d "%~dp0"
g++ main.cpp -o app
if %errorlevel% neq 0 (
    echo C++ compilation failed!
    pause
    exit /b 1
)
python server.py