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

@available(macOS 27.3, *)
@AppIntent(.tool)
struct SetPositionGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Set GSequencer Position"

    static var description: IntentDescription = "Set the Position of GSequencer."

    @Parameter(title: "Position [tact]",
               default: 0.0)
    var positionTact: Double

    @Parameter(title: "Position [beat]",
               default: 0.0)
    var positionBeat: Double

    init() {}

    init(positionTact: Double, positionBeat: Double) {
        self.positionTact = positionTact
        self.positionBeat = positionBeat
    }
    
    func perform() async throws -> some IntentResult {
          gsequencerLogMessage(str: "GSequencerIntents perform set position")
	 
   	 var status = ags_siri_ai_position(positionTact, positionBeat) == AGS_SIRI_AI_OK ? "ok": "failed"

	 return .result(dialog: "Position set: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct SetLoopGSequencerIntent: AppIntent {
    static var title: LocalizedStringResource = "Set GSequencer Loop"

    static var description = IntentDescription(
        "Enable or disable loop playback of GSequencer."
    )

    @Parameter(
        title: "Loop",
        description: "Whether loop playback should be enabled."
    )
    var loop: Bool

    func perform() async throws -> some IntentResult & ProvidesDialog {
    	gsequencerLogMessage(str: "GSequencerIntents perform set loop")

    	var status = ags_siri_ai_set_loop(loop ? 1 : 0);
	
        if loop {
            return .result(dialog: "Loop enabled.")
        } else {
            return .result(dialog: "Loop disabled.")
        }
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct SetLoopLeftGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Set GSequencer loop left"

    static var description: IntentDescription = "Set the loop left of GSequencer."

    @Parameter(title: "Loop left [tact]",
               default: 0.0)
    var loopLeftTact: Double

    @Parameter(title: "Loop left [beat]",
               default: 0.0)
    var loopLeftBeat: Double

    init() {}

    init(loopLeftTact: Double, loopLeftBeat: Double) {
        self.loopLeftTact = loopLeftTact
        self.loopLeftBeat = loopLeftBeat
    }
    
    func perform() async throws -> some IntentResult {
          gsequencerLogMessage(str: "GSequencerIntents perform set loop left")
	 
   	 var status = ags_siri_ai_loop_left(loopLeftTact, loopLeftBeat) == AGS_SIRI_AI_OK ? "ok": "failed"

	 return .result(dialog: "Loop left set: \(status)")
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct SetLoopRightGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource = "Set GSequencer loop right"

    static var description: IntentDescription = "Set the loop right of GSequencer."

    @Parameter(title: "Loop right [tact]",
               default: 0.0)
    var loopRightTact: Double

    @Parameter(title: "Loop right [beat]",
               default: 0.0)
    var loopRightBeat: Double

    init() {}

    init(loopRightTact: Double, loopRightBeat: Double) {
        self.loopRightTact = loopRightTact
        self.loopRightBeat = loopRightBeat
    }
    
    func perform() async throws -> some IntentResult {
          gsequencerLogMessage(str: "GSequencerIntents perform set loop right")
	 
   	 var status = ags_siri_ai_loop_right(loopRightTact, loopRightBeat) == AGS_SIRI_AI_OK ? "ok": "failed"

	 return .result(dialog: "Loop right set: \(status)")
    }
}
