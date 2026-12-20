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
struct SetGSequencerTempoIntent: AppIntent {

    static let title: LocalizedStringResource = "Set GSequencer Tempo [BPM]"

    static let description: IntentDescription = IntentDescription("Changes the tempo in BPM of GSequencer.")

    @Parameter(title: "Tempo",
               default: 120.0)
    var bpm: Double

    init() {}

    init(bpm: Double) {
        self.bpm = bpm
    }
    
    func perform() async throws -> some IntentResult {
         gsequencerLogMessage(str: "GSequencerIntents perform set tempo \(bpm) BPM")
	 
        var status = ags_siri_ai_set_tempo(bpm) == AGS_SIRI_AI_OK ? "ok": "failed"
        
        return .result(dialog: "Tempo changed to \(bpm) BPM: \(status)")
    }
}
