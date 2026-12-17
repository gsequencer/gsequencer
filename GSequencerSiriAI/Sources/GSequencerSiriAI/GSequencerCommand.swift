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

enum GSequencerOperation: String, Codable {
    case play = "transport.play"
    case stop = "transport.stop"
    case forward = "transport.forward"
    case backwards = "transport.backwards"
    case setTempo = "tempo.set"
    case openProject = "project.open"
    case saveProject = "project.save"
    case saveAsProject = "project.saveAs"
    case exportProject = "project.export"
    case aboutProject = "project.about"
    case quit = "project.quit"
    case status = "application.status"
}

struct GSequencerRequest: Codable {
    let version: Int
    let requestID: UUID
    let operation: GSequencerOperation
    let parameters: [String: String]
}

struct GSequencerResponse: Codable {
    let version: Int
    let requestID: UUID
    let accepted: Bool
    let executed: Bool
    let message: String
}
