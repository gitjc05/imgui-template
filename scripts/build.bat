@echo off
setlocal

set "BUILD_TYPE=%~1"
if not defined BUILD_TYPE set "BUILD_TYPE=release"
if /i not "%BUILD_TYPE%"=="release" if /i not "%BUILD_TYPE%"=="debug" (
    echo Usage: scripts\build.bat [release^|debug]
    exit /b 1
)

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo Visual Studio Installer could not be found.
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VS_PATH=%%i"
if not defined VS_PATH (
    echo A Visual Studio C++ toolchain could not be found.
    exit /b 1
)

call "%VS_PATH%\Common7\Tools\VsDevCmd.bat" -arch=amd64 >nul
if errorlevel 1 exit /b %errorlevel%

cmake --preset %BUILD_TYPE%
if errorlevel 1 exit /b %errorlevel%

cmake --build --preset %BUILD_TYPE%
