@echo off
setlocal

set "MY_PREFIX=[INFO]"
set "MY_ENGINESOURCE=D:\Extras\UE584"
set "MY_PROJECTSDIR=D:\UEProjects"
set "MY_PROJECTNAME=CreateWithCode"

set "MY_CURRENTPROJECT=%MY_PROJECTSDIR%\%MY_PROJECTNAME%"
set "MY_UNREALBUILDTOOLDIR=%MY_ENGINESOURCE%\Engine\Binaries\DotNET\UnrealBuildTool"

echo ===========================
echo 1. Generating Project Files
echo ===========================

call "%MY_ENGINESOURCE%\GenerateProjectFiles.bat" -project="%MY_CURRENTPROJECT%\%MY_PROJECTNAME%.uproject" -game -engine -vscode

if errorlevel 1 (
	echo %MY_PREFIX% %MY_PROJECTNAME% Project File Generation Failed.
	pause
	exit /b 1
)

echo ===========================
echo 2. Generating Clang database
echo ===========================

"%MY_UNREALBUILDTOOLDIR%\UnrealBuildTool.exe" -mode=GenerateClangDatabase -project="%MY_CURRENTPROJECT%\%MY_PROJECTNAME%.uproject" %MY_PROJECTNAME%Editor Win64 Development -OutputDir="%MY_CURRENTPROJECT%"

if errorlevel 1 (
	echo %MY_PREFIX% %MY_PROJECTNAME% Clang database generation failed.
	pause
	exit /b 1
)

echo %MY_PREFIX% Done.
pause