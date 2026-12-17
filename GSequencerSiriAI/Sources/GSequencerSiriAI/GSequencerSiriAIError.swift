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

import Foundation

public enum GSequencerSiriAIError: Error, LocalizedError {
    case notConnected
    case invalidArgument
    case commandFailed
    case unknownStatus(Int32)

    public var errorDescription: String? {
        switch self {
        case .notConnected:
            return "GSequencer is not connected."
        case .invalidArgument:
            return "Invalid GSequencer command argument."
        case .commandFailed:
            return "GSequencer command failed."
        case .unknownStatus(let status):
            return "Unknown GSequencer status: \(status)"
        }
    }
}
