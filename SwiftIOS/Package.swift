//  Project.swift
//  WitchCovenRun
//
//  Project configuration for Swift Package Manager

import PackageDescription

let package = Package(
    name: "WitchCovenRun",
    platforms: [
        .iOS(.v16),
        .macOS(.v13)
    ],
    products: [
        .executable(name: "WitchCovenRun", targets: ["WitchCovenRun"])
    ],
    dependencies: [],
    targets: [
        .executableTarget(
            name: "WitchCovenRun",
            dependencies: [],
            resources: [
                .process("Resources")
            ]
        ),
        .testTarget(
            name: "WitchCovenRunTests",
            dependencies: ["WitchCovenRun"]
        )
    ]
)