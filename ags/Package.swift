// swift-tools-version: 6.3
// The swift-tools-version declares the minimum version of Swift required to build this package.

import PackageDescription

let package = Package(
    name: "GSequencerSiriAI",
    products: [
        // Products define the executables and libraries a package produces, making them visible to other packages.
        .library(
            name: "GSequencerSiriAI",
            type: .static,
            targets: ["GSequencerSiriAI"]
        ),
    ],
    targets: [
        // Targets are the basic building blocks of a package, defining a module or a test suite.
        // Targets can depend on other targets in this package and products from dependencies.
        .binaryTarget(
            name: "AgsSiriAIC",
            path: "Artifacts/GSequencerSiriAI.xcframework"
        ),
        .target(
            name: "GSequencerSiriAI",
            dependencies: ["AgsSiriAIC"],
            path: "Sources/GSequencerSiriAI"
        )

    ],
    swiftLanguageModes: [.v6]
)
