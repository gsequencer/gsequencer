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
         gsequencerLogMessage(str: "GSequencerIntents perform show notation editor")
	 
    	 var status = ags_siri_ai_show_notation_editor() == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "Show notation editor: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ShowAutomationGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show automation in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show automation in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
         gsequencerLogMessage(str: "GSequencerIntents perform show automation editor")
	 
    	 var status = ags_siri_ai_show_automation_editor() == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "Show automation editor: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ShowWaveGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show wave in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show wave in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
         gsequencerLogMessage(str: "GSequencerIntents perform show wave editor")
	 
    	 var status = ags_siri_ai_show_wave_editor() == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "Show wave editor: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ShowTempoGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show tempo in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show tempo in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
         gsequencerLogMessage(str: "GSequencerIntents perform show tempo editor")
	 
    	 var status = ags_siri_ai_show_tempo_editor() == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "Show tempo editor: \(status)")
    }
}
