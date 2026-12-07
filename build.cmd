@echo off
call "%~dp0arduino.cmd" compile --fqbn arduino:avr:uno --warnings all --build-path "%~dp0.build\uno" "%~dp0Autonomous_Vehicle"
exit /b %errorlevel%
