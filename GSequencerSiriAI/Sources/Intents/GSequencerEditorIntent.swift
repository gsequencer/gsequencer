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

import AppIntents
import Foundation
import AgsSiriAIC

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ShowNotationGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show notation in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show notation in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.getInstance().execute(
            command: "show-notation-editor",
            parameters: [:]
        )

        return .result(
            dialog: "Editor shows notation."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ShowAutomationGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show automation in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show automation in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.getInstance().execute(
            command: "show-automation-editor",
            parameters: [:]
        )

        return .result(
            dialog: "Editor shows automation."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ShowWaveGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show wave in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show wave in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.getInstance().execute(
            command: "show-wave-editor",
            parameters: [:]
        )

        return .result(
            dialog: "Editor shows wave."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ShowTempoGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show tempo in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show tempo in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.getInstance().execute(
            command: "show-tempo-editor",
            parameters: [:]
        )

        return .result(
            dialog: "Editor shows tempo."
        )
    }
}
