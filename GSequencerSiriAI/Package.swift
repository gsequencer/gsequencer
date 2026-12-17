//
// GSequencer - Application Intents for GSequencer
//
// Copyright (C) 2026 Joël Krähemann
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
// See the GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.
//

// swift-tools-version: 6.3
// The swift-tools-version declares the minimum version of Swift required to build this package.

import PackageDescription

let package = Package(
        name: "GSequencerIntents",  
        platforms: [
          .macOS(.v27)
        ],
        products: [
          // Products define the executables and libraries a package produces, making them visible to other packages.
          .library(
              name: "GSequencerIntents",
              type: .dynamic,
              targets: ["GSequencerIntents"]
          ),
        ],
        targets: [
          // Targets are the basic building blocks of a package, defining a module or a test suite.
          // Targets can depend on other targets in this package and products from dependencies.
          .binaryTarget(
              name: "AgsSiriAIC",
              path: "Artifacts/GSequencerIntents.artifactbundle"
          ),
          .target(
              name: "GSequencerIntents",
              dependencies: ["AgsSiriAIC"],
              path: "Sources",
              sources: [
                  "GSequencerIntents",
                  "Intents",
            ]
          ),
        ],
swiftLanguageModes: [.v6])
