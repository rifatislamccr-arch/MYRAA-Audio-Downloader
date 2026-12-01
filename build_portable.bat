@echo off
setlocal
cd /d "%~dp0"

if "%QT_ROOT%"=="" (
  echo ERROR: Set QT_ROOT to your Qt MSVC 2022 64-bit folder.
  echo Example: set QT_ROOT=C:\Qt\6.8.3\msvc2022_64
  pause
  exit /b 1
)

where cmake >nul 2>nul
if errorlevel 1 (
  echo ERROR: CMake was not found in PATH.
  pause
  exit /b 1
)

if not exist "%QT_ROOT%\bin\windeployqt.exe" (
  echo ERROR: windeployqt.exe was not found under QT_ROOT.
  pause
  exit /b 1
)

cmake -S . -B build -DCMAKE_PREFIX_PATH="%QT_ROOT%"
if errorlevel 1 goto failed

cmake --build build --config Release
if errorlevel 1 goto failed

if exist "portable" rmdir /s /q "portable"
mkdir "portable"

copy /Y "build\Release\MYRAA_Audio_Downloader.exe" "portable\"
if errorlevel 1 goto failed

"%QT_ROOT%\bin\windeployqt.exe" --release --compiler-runtime "portable\MYRAA_Audio_Downloader.exe"
if errorlevel 1 goto failed

if exist "third_party\ffmpeg\ffmpeg.exe" (
  copy /Y "third_party\ffmpeg\ffmpeg.exe" "portable\ffmpeg.exe"
) else (
  echo.
  echo WARNING: ffmpeg.exe not found in third_party\ffmpeg.
  echo Copy a Windows FFmpeg build there, then run this script again.
)

copy /Y "README_PORTABLE_BN.txt" "portable\README.txt" >nul

echo.
echo PORTABLE PACKAGE CREATED:
echo %CD%\portable\
echo Copy the complete portable folder to another Windows 10 PC.
echo Do not copy only the EXE; Qt runtime DLLs and FFmpeg are needed.
echo.
pause
exit /b 0

:failed
echo.
echo BUILD FAILED. Check the errors above.
pause
exit /b 1
