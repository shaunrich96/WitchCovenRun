#!/bin/bash

# WitchCovenRun iOS Build Script
# Builds the Swift/SpriteKit version for iOS

set -e

PROJECT_DIR="/Users/shaunrich96/WitchCovenRun/SwiftIOS"
PROJECT_NAME="WitchCovenRun"
SCHEME="WitchCovenRun"

echo "========================================"
echo "WitchCovenRun iOS Build Script"
echo "========================================"

# Function to build for iOS Simulator
build_simulator() {
    echo "Building for iOS Simulator..."
    
    xcodebuild \
        -project "${PROJECT_DIR}/${PROJECT_NAME}.xcodeproj" \
        -scheme "${SCHEME}" \
        -configuration Release \
        -sdk iphonesimulator \
        -derivedDataPath "${PROJECT_DIR}/Build" \
        -destination "platform=iOS Simulator,name=iPhone 15" \
        CODE_SIGN_IDENTITY="" \
        CODE_SIGNING_REQUIRED=NO \
        CODE_SIGNING_ALLOWED=NO \
        build
    
    echo "✅ Simulator build completed!"
    echo "App location: ${PROJECT_DIR}/Build/Build/Products/Release-iphonesimulator/${PROJECT_NAME}.app"
}

# Function to build for iOS Device
build_device() {
    echo "Building for iOS Device..."
    
    xcodebuild \
        -project "${PROJECT_DIR}/${PROJECT_NAME}.xcodeproj" \
        -scheme "${SCHEME}" \
        -configuration Release \
        -sdk iphoneos \
        -derivedDataPath "${PROJECT_DIR}/Build" \
        CODE_SIGN_IDENTITY="" \
        CODE_SIGNING_REQUIRED=NO \
        CODE_SIGNING_ALLOWED=NO \
        build
    
    echo "✅ Device build completed!"
    echo "App location: ${PROJECT_DIR}/Build/Build/Products/Release-iphoneos/${PROJECT_NAME}.app"
}

# Function to run tests
run_tests() {
    echo "Running tests..."
    
    xcodebuild \
        -project "${PROJECT_DIR}/${PROJECT_NAME}.xcodeproj" \
        -scheme "${SCHEME}" \
        -sdk iphonesimulator \
        -destination "platform=iOS Simulator,name=iPhone 15" \
        -enableCodeCoverage YES \
        test
    
    echo "✅ Tests completed!"
}

# Function to create archive
create_archive() {
    echo "Creating archive for App Store..."
    
    ARCHIVE_PATH="${PROJECT_DIR}/Build/Archives/${PROJECT_NAME}.xcarchive"
    
    xcodebuild \
        -project "${PROJECT_DIR}/${PROJECT_NAME}.xcodeproj" \
        -scheme "${SCHEME}" \
        -configuration Release \
        -archivePath "${ARCHIVE_PATH}" \
        -destination "generic/platform=iOS" \
        archive
    
    echo "✅ Archive created at: ${ARCHIVE_PATH}"
    
    # Export IPA
    export_ipa "${ARCHIVE_PATH}"
}

# Function to export IPA
export_ipa() {
    local archive_path=$1
    local export_path="${PROJECT_DIR}/Build/IPA"
    
    cat > "${PROJECT_DIR}/Build/ExportOptions.plist" << EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>method</key>
    <string>app-store</string>
    <key>teamID</key>
    <string>\$(TEAM_ID)</string>
    <key>uploadBitcode</key>
    <false/>
    <key>uploadSymbols</key>
    <true/>
    <key>compileBitcode</key>
    <false/>
</dict>
</plist>
EOF
    
    xcodebuild \
        -exportArchive \
        -archivePath "${archive_path}" \
        -exportPath "${export_path}" \
        -exportOptionsPlist "${PROJECT_DIR}/Build/ExportOptions.plist"
    
    echo "✅ IPA exported to: ${export_path}"
}

# Function to clean build
clean_build() {
    echo "Cleaning build artifacts..."
    
    xcodebuild \
        -project "${PROJECT_DIR}/${PROJECT_NAME}.xcodeproj" \
        -scheme "${SCHEME}" \
        clean
    
    rm -rf "${PROJECT_DIR}/Build"
    rm -rf "${PROJECT_DIR}/DerivedData"
    
    echo "✅ Clean completed!"
}

# Parse arguments
case "${1}" in
    simulator)
        build_simulator
        ;;
    device)
        build_device
        ;;
    test)
        run_tests
        ;;
    archive)
        create_archive
        ;;
    clean)
        clean_build
        ;;
    all)
        build_simulator
        build_device
        run_tests
        ;;
    *)
        echo "Usage: $0 {simulator|device|test|archive|clean|all}"
        echo ""
        echo "Commands:"
        echo "  simulator  - Build for iOS Simulator"
        echo "  device     - Build for iOS Device (no signing)"
        echo "  test       - Run unit tests"
        echo "  archive    - Create App Store archive"
        echo "  clean      - Clean build artifacts"
        echo "  all        - Build simulator, device, and run tests"
        exit 1
        ;;
esac