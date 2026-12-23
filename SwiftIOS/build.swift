//  BuildScript.swift
//  WitchCovenRun
//
//  Build and deployment script for iOS

import Foundation
import ArgumentParser

struct BuildCommand: ParsableCommand {
    static let configuration = CommandConfiguration(
        commandName: "build",
        abstract: "Build WitchCovenRun for iOS",
        subcommands: [BuildIOS.self, BuildMac.self, Test.self, Archive.self]
    )
}

struct BuildIOS: ParsableCommand {
    static let configuration = CommandConfiguration(
        commandName: "ios",
        abstract: "Build for iOS device/simulator"
    )
    
    @Option(name: .shortAndLong, help: "Build configuration (Debug/Release)")
    var configuration: String = "Release"
    
    @Option(name: .shortAndLong, help: "Target SDK (iphoneos/iphonesimulator)")
    var sdk: String = "iphoneos"
    
    @Option(name: .shortAndLong, help: "Output directory")
    var output: String = "./Build"
    
    @Flag(name: .shortAndLong, help: "Clean before build")
    var clean: Bool = false
    
    func run() throws {
        let projectPath = "WitchCovenRun.xcodeproj"
        let scheme = "WitchCovenRun"
        
        var arguments = [
            "xcodebuild",
            "-project", projectPath,
            "-scheme", scheme,
            "-configuration", configuration,
            "-sdk", sdk,
            "-derivedDataPath", output,
            "CODE_SIGN_IDENTITY=\"\"",
            "CODE_SIGNING_REQUIRED=NO",
            "CODE_SIGNING_ALLOWED=NO"
        ]
        
        if clean {
            arguments.insert("clean", at: 1)
        }
        
        let process = Process()
        process.executableURL = URL(fileURLWithPath: "/usr/bin/xcodebuild")
        process.arguments = Array(arguments.dropFirst())
        
        print("Building WitchCovenRun for iOS (\(sdk))...")
        print("Command: \(arguments.joined(separator: " "))")
        
        try process.run()
        process.waitUntilExit()
        
        if process.terminationStatus == 0 {
            print("✅ Build successful!")
            print("App location: \(output)/Build/Products/\(configuration)-\(sdk)/WitchCovenRun.app")
        } else {
            print("❌ Build failed!")
            throw ExitCode(1)
        }
    }
}

struct BuildMac: ParsableCommand {
    static let configuration = CommandConfiguration(
        commandName: "mac",
        abstract: "Build for macOS"
    )
    
    @Option(name: .shortAndLong, help: "Build configuration (Debug/Release)")
    var configuration: String = "Release"
    
    @Option(name: .shortAndLong, help: "Output directory")
    var output: String = "./Build"
    
    @Flag(name: .shortAndLong, help: "Clean before build")
    var clean: Bool = false
    
    func run() throws {
        let projectPath = "WitchCovenRun.xcodeproj"
        let scheme = "WitchCovenRun"
        
        var arguments = [
            "xcodebuild",
            "-project", projectPath,
            "-scheme", scheme,
            "-configuration", configuration,
            "-destination", "platform=macOS",
            "-derivedDataPath", output
        ]
        
        if clean {
            arguments.insert("clean", at: 1)
        }
        
        let process = Process()
        process.executableURL = URL(fileURLWithPath: "/usr/bin/xcodebuild")
        process.arguments = Array(arguments.dropFirst())
        
        print("Building WitchCovenRun for macOS...")
        
        try process.run()
        process.waitUntilExit()
        
        if process.terminationStatus == 0 {
            print("✅ Build successful!")
            print("App location: \(output)/Build/Products/\(configuration)/WitchCovenRun.app")
        } else {
            print("❌ Build failed!")
            throw ExitCode(1)
        }
    }
}

struct Test: ParsableCommand {
    static let configuration = CommandConfiguration(
        commandName: "test",
        abstract: "Run unit tests"
    )
    
    @Option(name: .shortAndLong, help: "Target SDK")
    var sdk: String = "iphonesimulator"
    
    func run() throws {
        let projectPath = "WitchCovenRun.xcodeproj"
        let scheme = "WitchCovenRun"
        
        let arguments = [
            "xcodebuild",
            "test",
            "-project", projectPath,
            "-scheme", scheme,
            "-sdk", sdk,
            "-destination", "platform=iOS Simulator,name=iPhone 15",
            "-enableCodeCoverage", "YES"
        ]
        
        let process = Process()
        process.executableURL = URL(fileURLWithPath: "/usr/bin/xcodebuild")
        process.arguments = Array(arguments.dropFirst())
        
        print("Running tests...")
        
        try process.run()
        process.waitUntilExit()
        
        if process.terminationStatus == 0 {
            print("✅ All tests passed!")
        } else {
            print("❌ Tests failed!")
            throw ExitCode(1)
        }
    }
}

struct Archive: ParsableCommand {
    static let configuration = CommandConfiguration(
        commandName: "archive",
        abstract: "Create archive for App Store distribution"
    )
    
    @Option(name: .shortAndLong, help: "Output directory")
    var output: String = "./Build/Archives"
    
    func run() throws {
        let projectPath = "WitchCovenRun.xcodeproj"
        let scheme = "WitchCovenRun"
        let archivePath = "\(output)/WitchCovenRun.xcarchive"
        
        let arguments = [
            "xcodebuild",
            "archive",
            "-project", projectPath,
            "-scheme", scheme,
            "-configuration", "Release",
            "-archivePath", archivePath,
            "-destination", "generic/platform=iOS"
        ]
        
        let process = Process()
        process.executableURL = URL(fileURLWithPath: "/usr/bin/xcodebuild")
        process.arguments = Array(arguments.dropFirst())
        
        print("Creating archive for App Store...")
        
        try process.run()
        process.waitUntilExit()
        
        if process.terminationStatus == 0 {
            print("✅ Archive created at: \(archivePath)")
            
            // Export IPA
            try exportIPA(archivePath: archivePath, outputDir: output)
        } else {
            print("❌ Archive failed!")
            throw ExitCode(1)
        }
    }
    
    private func exportIPA(archivePath: String, outputDir: String) throws {
        let exportOptionsPlist = """
        <?xml version="1.0" encoding="UTF-8"?>
        <!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
        <plist version="1.0">
        <dict>
            <key>method</key>
            <string>app-store</string>
            <key>teamID</key>
            <string>$(TEAM_ID)</string>
            <key>uploadBitcode</key>
            <false/>
            <key>uploadSymbols</key>
            <true/>
            <key>compileBitcode</key>
            <false/>
        </dict>
        </plist>
        """
        
        let exportOptionsPath = "\(outputDir)/ExportOptions.plist"
        try exportOptionsPlist.write(toFile: exportOptionsPath, atomically: true, encoding: .utf8)
        
        let exportPath = "\(outputDir)/IPA"
        
        let arguments = [
            "xcodebuild",
            "-exportArchive",
            "-archivePath", archivePath,
            "-exportPath", exportPath,
            "-exportOptionsPlist", exportOptionsPath
        ]
        
        let process = Process()
        process.executableURL = URL(fileURLWithPath: "/usr/bin/xcodebuild")
        process.arguments = Array(arguments.dropFirst())
        
        print("Exporting IPA...")
        
        try process.run()
        process.waitUntilExit()
        
        if process.terminationStatus == 0 {
            print("✅ IPA exported to: \(exportPath)")
        } else {
            print("⚠️  Archive created but IPA export failed (check team ID)")
        }
    }
}

// Main entry
BuildCommand.main()