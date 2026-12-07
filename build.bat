@echo off
REM ==========================================================
REM  Bien dich & chay PRO_CTDL_3 - Quan ly thu vien (Windows)
REM  Yeu cau: g++ (MSYS2 UCRT64 / MinGW-w64) da co trong PATH
REM ==========================================================
cd /d "%~dp0"
if not exist build mkdir build

echo [1/3] Bien dich chuong trinh chinh...
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/Date.cpp src/Validation.cpp src/Models.cpp src/LibraryService.cpp src/ConsoleUI.cpp src/AppController.cpp src/main.cpp -o build/library_app.exe
if errorlevel 1 goto :error

echo [2/3] Bien dich bo kiem thu tu dong...
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/Date.cpp src/Validation.cpp src/Models.cpp src/LibraryService.cpp tests/test_runner.cpp -o build/test_runner.exe
if errorlevel 1 goto :error

echo [3/3] Chay kiem thu tu dong...
build\test_runner.exe
echo.
echo Bien dich thanh cong. Nhan phim bat ky de mo chuong trinh...
pause >nul
build\library_app.exe
goto :eof

:error
echo.
echo [LOI] Bien dich that bai. Kiem tra lai g++ da duoc cai dat va them vao PATH chua.
pause
