@echo off
setlocal
set "ARDUINO_DIRECTORIES_DATA=%~dp0.tools\arduino-data"
set "ARDUINO_DIRECTORIES_DOWNLOADS=%~dp0.tools\downloads"
set "ARDUINO_DIRECTORIES_USER=%~dp0.tools\sketchbook"
set "ARDUINO_BUILD_CACHE_PATH=%~dp0.tools\build-cache"
"%~dp0.tools\arduino-cli\arduino-cli.exe" %*
exit /b %errorlevel%
