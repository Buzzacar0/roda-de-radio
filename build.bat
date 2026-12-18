@echo off
rem Roda de Radio: compila build\RodaDeRadio.asi (e build\RodaDeRadioMenu.dll, a pagina do Menyoo).
rem Precisa do Visual Studio 2022 (ou Build Tools) com "Desenvolvimento para desktop com C++" (traz o CMake).
setlocal
cd /d "%~dp0"
echo %CMDCMDLINE% | findstr /I /C:"/c " >nul && set "PAUSE_AT_END=1"
where cl >nul 2>&1 && goto have_cl
set "VCVARS="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto no_vswhere
setlocal EnableDelayedExpansion
for /f "usebackq delims=" %%I in (`""!VSWHERE!" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath"`) do if exist "%%I\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%I\VC\Auxiliary\Build\vcvars64.bat"
endlocal & set "VCVARS=%VCVARS%"
:no_vswhere
if not defined VCVARS (echo Nao achei o compilador C++ do Visual Studio. & goto fail)
call "%VCVARS%" >nul
:have_cl
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release >nul || goto fail
cmake --build build || goto fail
echo Pronto: build\RodaDeRadio.asi
goto done
:fail
echo Falhou.
set "FAILED=1"
:done
if defined PAUSE_AT_END pause
if defined FAILED exit /b 1
exit /b 0
