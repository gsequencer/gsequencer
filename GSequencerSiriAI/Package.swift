// swift-tools-version: 6.3
// The swift-tools-version declares the minimum version of Swift required to build this package.

import PackageDescription

let package = Package(
        name: "GSequencerSiriAI",  
        platforms: [
          .macOS(.v13)
        ],
        products: [
          // Products define the executables and libraries a package produces, making them visible to other packages.
          .library(
              name: "GSequencerSiriAI",
              type: .dynamic,
              targets: ["GSequencerSiriAI"]
          ),
        ],
        targets: [
          // Targets are the basic building blocks of a package, defining a module or a test suite.
          // Targets can depend on other targets in this package and products from dependencies.
          .binaryTarget(
              name: "AgsSiriAIC",
              path: "Artifacts/GSequencerSiriAI.artifactbundle"
          ),
          .target(
              name: "GSequencerSiriAI",
              dependencies: ["AgsSiriAIC"],
              path: "Sources",
              sources: [
                  "GSequencerSiriAI",
                  "Intents",
            ]
          ),
        ],
swiftLanguageModes: [.v6])
