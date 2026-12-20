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
struct OpenGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Open GSequencer File"

    static var description: IntentDescription = "Open the file of GSequencer."

    @Parameter(title: "Filename")
    var filename: String?

    func perform() async throws -> some IntentResult {
        gsequencerLogMessage(str: "GSequencerIntents perform open \(filename)")
	
        var charArray: [CChar]? = filename != nil ? Array(filename!.utf8CString): nil

	var status = ags_siri_ai_open(&charArray) == AGS_SIRI_AI_OK ? "ok": "failed"
	
        return .result(dialog: "File opened from \(filename): \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct SaveGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Save GSequencer File"

    static var description: IntentDescription = "Save the file of GSequencer."

    func perform() async throws -> some IntentResult {
        gsequencerLogMessage(str: "GSequencerIntents perform save")
	
    	 var status = ags_siri_ai_save() == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "File saved: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct SaveAsGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Save GSequencer File as"

    static var description: IntentDescription = "Save the file of GSequencer as."

    @Parameter(title: "Filename")
    var filename: String?
    
    func perform() async throws -> some IntentResult {
        gsequencerLogMessage(str: "GSequencerIntents perform save-as \(filename)")
	
        var charArray: [CChar]? = filename != nil ? Array(filename!.utf8CString): nil

	var status = ags_siri_ai_save_as(&charArray) == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "File saved as \(filename): \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ExportGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Export PCM Audio Data From GSequencer To File"

    static var description: IntentDescription = "Export PCM audio data from GSequencer to file."

    func perform() async throws -> some IntentResult {
       gsequencerLogMessage(str: "GSequencerIntents perform export")
	
       var status = ags_siri_ai_export() == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "PCM audio data export: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AboutGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "About GSequencer"

    static var description: IntentDescription = "About GSequencer."

    func perform() async throws -> some IntentResult {
        gsequencerLogMessage(str: "GSequencerIntents perform about")
	
        var status = ags_siri_ai_about() == AGS_SIRI_AI_OK ? "ok": "failed"
	
        return .result(dialog: "About GSequencer: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct QuitGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Quit GSequencer"

    static var description: IntentDescription = "Quit GSequencer."

    func perform() async throws -> some IntentResult {
        gsequencerLogMessage(str: "GSequencerIntents perform quit")
	
        var status = ags_siri_ai_quit() == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "Application quit: \(status)")
    }
}
