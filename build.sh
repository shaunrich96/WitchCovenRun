#!/bin/bash

# WitchCovenRun Build Script for Unreal Engine 5.9
# Builds for Android and iOS

set -e

PROJECT_PATH="/Users/shaunrich96/WitchCovenRun/WitchCovenRun.uproject"
UE_PATH="/Users/Shared/EpicGames/UE_5.9"
BUILD_TOOL="${UE_PATH}/Engine/Build/BatchFiles/RunUAT.sh"

echo "========================================"
echo "WitchCovenRun Build Script"
echo "========================================"

# Function to build for Android
build_android() {
    echo "Building for Android..."
    
    # Build the project
    "${BUILD_TOOL}" BuildCookRun \
        -project="${PROJECT_PATH}" \
        -noP4 \
        -platform=Android \
        -clientconfig=Shipping \
        -build \
        -cook \
        -unversionedcookedcontent \
        -compressed \
        -stage \
        -pak \
        -archive \
        -archivedirectory="/Users/shaunrich96/Builds/Android" \
        -package \
        -prereqs \
        -nodebuginfo \
        -targetplatform=Android \
        -utf8output
    
    echo "Android build completed!"
    echo "APK location: /Users/shaunrich96/Builds/Android/WitchCovenRun/Android/WitchCovenRun-arm64.apk"
}

# Function to build for iOS
build_ios() {
    echo "Building for iOS..."
    
    # Build the project
    "${BUILD_TOOL}" BuildCookRun \
        -project="${PROJECT_PATH}" \
        -noP4 \
        -platform=IOS \
        -clientconfig=Shipping \
        -build \
        -cook \
        -unversionedcookedcontent \
        -compressed \
        -stage \
        -pak \
        -archive \
        -archivedirectory="/Users/shaunrich96/Builds/iOS" \
        -package \
        -prereqs \
        -nodebuginfo \
        -targetplatform=IOS \
        -utf8output
    
    echo "iOS build completed!"
    echo "IPA location: /Users/shaunrich96/Builds/iOS/WitchCovenRun/IOS/WitchCovenRun.ipa"
}

# Function to build for Windows
build_windows() {
    echo "Building for Windows..."
    
    "${BUILD_TOOL}" BuildCookRun \
        -project="${PROJECT_PATH}" \
        -noP4 \
        -platform=Win64 \
        -clientconfig=Shipping \
        -build \
        -cook \
        -unversionedcookedcontent \
        -compressed \
        -stage \
        -pak \
        -archive \
        -archivedirectory="/Users/shaunrich96/Builds/Windows" \
        -package \
        -prereqs \
        -nodebuginfo \
        -targetplatform=Win64 \
        -utf8output
    
    echo "Windows build completed!"
    echo "EXE location: /Users/shaunrich96/Builds/Windows/WitchCovenRun/Windows/WitchCovenRun.exe"
}

# Function to build for Mac
build_mac() {
    echo "Building for Mac..."
    
    "${BUILD_TOOL}" BuildCookRun \
        -project="${PROJECT_PATH}" \
        -noP4 \
        -platform=Mac \
        -clientconfig=Shipping \
        -build \
        -cook \
        -unversionedcookedcontent \
        -compressed \
        -stage \
        -pak \
        -archive \
        -archivedirectory="/Users/shaunrich96/Builds/Mac" \
        -package \
        -prereqs \
        -nodebuginfo \
        -targetplatform=Mac \
        -utf8output
    
    echo "Mac build completed!"
    echo "App location: /Users/shaunrich96/Builds/Mac/WitchCovenRun/Mac/WitchCovenRun.app"
}

# Parse arguments
case "${1}" in
    android)
        build_android
        ;;
    ios)
        build_ios
        ;;
    windows)
        build_windows
        ;;
    mac)
        build_mac
        ;;
    all)
        build_android
        build_ios
        build_windows
        build_mac
        ;;
    *)
        echo "Usage: $0 {android|ios|windows|mac|all}"
        echo ""
        echo "Builds WitchCovenRun for the specified platform(s)"
        exit 1
        ;;
esac