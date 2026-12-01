@echo off
setlocal
cd /d "%~dp0"
if "%QT_ROOT%"=="" (
  echo Set QT_ROOT first, e.g. C:\Qt\6.8.3\msvc2022_64
  echo Then run this file from a VS 2022 Developer Command Prompt.
  pause
  exit /b 1
)
cmake -S . -B build -DCMAKE_PREFIX_PATH="%QT_ROOT%"
if errorlevel 1 goto failed
cmake --build build --config Release
if errorlevel 1 goto failed

set OUT=package
if not exist "%OUT%" mkdir "%OUT%"
copy /Y "build\Release\MYRAA_Audio_Downloader.exe" "%OUT%\"
"%QT_ROOT%\bin\windeployqt.exe" --release --compiler-runtime "%OUT%\MYRAA_Audio_Downloader.exe"
if exist "third_party\ffmpeg\ffmpeg.exe" (
  copy /Y "third_party\ffmpeg\ffmpeg.exe" "%OUT%\ffmpeg.exe"
) else (
  echo IMPORTANT: Copy your licensed ffmpeg.exe into third_party\ffmpeg\ then rerun this script.
)
echo.
echo Package folder: %CD%\%OUT%
echo This folder contains the EXE and required runtime DLLs.
pause
exit /b 0
:failed
echo Build failed. Check Qt, CMake and Visual Studio setup.
pause
exit /b 1
