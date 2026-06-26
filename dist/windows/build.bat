@echo off
REM ============================================
REM  NICU 重症监护系统 — Windows 构建脚本
REM  依赖: Qt 5.10+ (MSVC 2015+), QWT 6.2+
REM ============================================

echo.
echo === NICU Build ===
echo.

REM -- 检查 qmake 是否在 PATH 中 --
where qmake >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] qmake not found. Please install Qt and add to PATH.
    echo         e.g. C:\Qt\Qt5.10.0\5.10.0\msvc2015\bin
    pause
    exit /b 1
)

REM -- 清理 --
if exist build rmdir /s /q build
mkdir build
cd build

REM -- 配置 --
echo [1/2] Running qmake...
qmake ..\NICU.pro
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] qmake failed. Check QWT paths in NICU.pro.
    pause
    exit /b 1
)

REM -- 编译 --
echo [2/2] Building...
nmake
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] Build failed.
    pause
    exit /b 1
)

echo.
echo === Build successful! ===
echo Binary: build\release\NICU.exe
echo Run:    build\release\NICU.exe
echo.
pause
