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
struct StartGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Start GSequencer Playback"

    static var description: IntentDescription = "Start the playback of GSequencer."

    func perform() async throws -> some IntentResult {
          gsequencerLogMessage(str: "GSequencerIntents perform start playback")
	 
   	 var status = ags_siri_ai_start() == AGS_SIRI_AI_OK ? "ok": "failed"

	 return .result(dialog: "Playback started: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct StopGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Stop GSequencer Playback"

    static var description: IntentDescription = "Stop the playback of GSequencer."

    func perform() async throws -> some IntentResult {
          gsequencerLogMessage(str: "GSequencerIntents perform stop playback")
	 
   	 var status = ags_siri_ai_stop() == AGS_SIRI_AI_OK ? "ok": "failed"

	 return .result(dialog: "Playback stopped: \(status)")
    }
}
