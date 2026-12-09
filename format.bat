@echo off
cd /d "%~dp0"

set "CLANG_FORMAT=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\Llvm\x64\bin\clang-format.exe

echo Formatting source files...

for %%D in (XYZEngine XYZRoguelike EngineTest) do (
    call :FormatDirectory "%%D"
    if errorlevel 1 exit /b 1
)

echo Formatting completed successfully!
pause
exit /b 0

:FormatDirectory
for /R "%~1" %%F in (*.cpp *.h) do (
    echo Formatting %%F
    "%CLANG_FORMAT%" -i "%%F"
    if errorlevel 1 exit /b 1
)
exit /b 0