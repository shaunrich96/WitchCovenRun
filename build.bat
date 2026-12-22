@echo off

REM WitchCovenRun Build Script for Unreal Engine 5.9 (Windows)
REM Builds for Android and iOS

set PROJECT_PATH=C:\Users\shaunrich96\WitchCovenRun\WitchCovenRun.uproject
set UE_PATH=C:\Program Files\Epic Games\UE_5.9
set BUILD_TOOL=%UE_PATH%\Engine\Build\BatchFiles\RunUAT.bat

echo ========================================
echo WitchCovenRun Build Script
echo ========================================

if "%1"=="" (
    echo Usage: build.bat {android^|ios^|windows^|mac^|all}
    echo.
    echo Builds WitchCovenRun for the specified platform(s)
    exit /b 1
)

REM Function to build for Android
:build_android
echo Building for Android...
"%BUILD_TOOL%" BuildCookRun ^
    -project="%PROJECT_PATH%" ^
    -noP4 ^
    -platform=Android ^
    -clientconfig=Shipping ^
    -build ^
    -cook ^
    -unversionedcookedcontent ^
    -compressed ^
    -stage ^
    -pak ^
    -archive ^
    -archivedirectory="C:\Users\shaunrich96\Builds\Android" ^
    -package ^
    -prereqs ^
    -nodebuginfo ^
    -targetplatform=Android ^
    -utf8output

echo Android build completed!
echo APK location: C:\Users\shaunrich96\Builds\Android\WitchCovenRun\Android\WitchCovenRun-arm64.apk
goto :eof

:build_ios
echo Building for iOS...
"%BUILD_TOOL%" BuildCookRun ^
    -project="%PROJECT_PATH%" ^
    -noP4 ^
    -platform=IOS ^
    -clientconfig=Shipping ^
    -build ^
    -cook ^
    -unversionedcookedcontent ^
    -compressed ^
    -stage ^
    -pak ^
    -archive ^
    -archivedirectory="C:\Users\shaunrich96\Builds\iOS" ^
    -package ^
    -prereqs ^
    -nodebuginfo ^
    -targetplatform=IOS ^
    -utf8output

echo iOS build completed!
echo IPA location: C:\Users\shaunrich96\Builds\iOS\WitchCovenRun\IOS\WitchCovenRun.ipa
goto :eof

:build_windows
echo Building for Windows...
"%BUILD_TOOL%" BuildCookRun ^
    -project="%PROJECT_PATH%" ^
    -noP4 ^
    -platform=Win64 ^
    -clientconfig=Shipping ^
    -build ^
    -cook ^
    -unversionedcookedcontent ^
    -compressed ^
    -stage ^
    -pak ^
    -archive ^
    -archivedirectory="C:\Users\shaunrich96\Builds\Windows" ^
    -package ^
    -prereqs ^
    -nodebuginfo ^
    -targetplatform=Win64 ^
    -utf8output

echo Windows build completed!
echo EXE location: C:\Users\shaunrich96\Builds\Windows\WitchCovenRun\Windows\WitchCovenRun.exe
goto :eof

:build_mac
echo Building for Mac...
"%BUILD_TOOL%" BuildCookRun ^
    -project="%PROJECT_PATH%" ^
    -noP4 ^
    -platform=Mac ^
    -clientconfig=Shipping ^
    -build ^
    -cook ^
    -unversionedcookedcontent ^
    -compressed ^
    -stage ^
    -pak ^
    -archive ^
    -archivedirectory="C:\Users\shaunrich96\Builds\Mac" ^
    -package ^
    -prereqs ^
    -nodebuginfo ^
    -targetplatform=Mac ^
    -utf8output

echo Mac build completed!
echo App location: C:\Users\shaunrich96\Builds\Mac\WitchCovenRun\Mac\WitchCovenRun.app
goto :eof

if "%1"=="android" goto build_android
if "%1"=="ios" goto build_ios
if "%1"=="windows" goto build_windows
if "%1"=="mac" goto build_mac
if "%1"=="all" (
    call :build_android
    call :build_ios
    call :build_windows
    call :build_mac
    goto :eof
)

echo Invalid platform: %1
echo Usage: build.bat {android^|ios^|windows^|mac^|all}
exit /b 1