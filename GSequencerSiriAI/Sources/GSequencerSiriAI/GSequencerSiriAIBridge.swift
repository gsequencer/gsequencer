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
import AgsSiriAIC

public enum GSequencerSiriAIBridgeError: Error, LocalizedError {
    case controllerNotInitialized
    case invalidAction(String)
    case missingOrInvalidParameter(name: String, expectedType: String)
    case executionFailed(code: Int32)

    public var errorDescription: String? {
        switch self {
        case .controllerNotInitialized:
            return "AgsSiriController failed to initialize."
        case .invalidAction(let action):
            return "Unsupported action: \(action)"
        case .missingOrInvalidParameter(let name, let expectedType):
            return "Parameter '\(name)' is missing or not of type \(expectedType)."
        case .executionFailed(let code):
            return "GSequencer engine returned error code \(code)."
        }
    }
}

public actor GSequencerSiriAIBridge {

    public static let shared = GSequencerSiriAIBridge()
    
    public init() {}

    // MARK: - Project

    public func open(filename: String) throws {
        var charArray: [CChar] = Array(filename.utf8CString)

        try check(status: ags_siri_ai_open(&charArray))
    }

    public func save() throws {
        try check(status: ags_siri_ai_save())
    }

    public func save_as(filename: String) throws {
        var charArray: [CChar] = Array(filename.utf8CString)
        
        try check(status: ags_siri_ai_save_as(&charArray))
    }

    public func export() throws {
        try check(status: ags_siri_ai_export())
    }

    public func preferences() throws {
        try check(status: ags_siri_ai_preferences())
    }

    public func about() throws {
        try check(status: ags_siri_ai_about())
    }

    public func quit() throws {
        try check(status: ags_siri_ai_quit())
    }

    // MARK: - Machine

    public func addPanel() throws {
        try check(status: ags_siri_ai_add_panel())
    }
    
    public func addSpectrometer() throws {
        try check(status: ags_siri_ai_add_spectrometer())
    }
    
    public func addEqualizer() throws {
        try check(status: ags_siri_ai_add_equalizer())
    }
    
    public func addMixer() throws {
        try check(status: ags_siri_ai_add_mixer())
    }
    
    public func addDrum() throws {
        try check(status: ags_siri_ai_add_drum())
    }
    
    public func addHybridSynth() throws {
        try check(status: ags_siri_ai_add_hybrid_synth())
    }
    
    public func addHybridFMSynth() throws {
        try check(status: ags_siri_ai_add_hybrid_fm_synth())
    }
    
    public func addStargazerSynth() throws {
        try check(status: ags_siri_ai_add_stargazer_synth())
    }
    
    public func addQuantumSynth() throws {
        try check(status: ags_siri_ai_add_quantum_synth())
    }
    
    public func addRavenSynth() throws {
        try check(status: ags_siri_ai_add_raven_synth())
    }
    
    public func addModularSynth() throws {
        try check(status: ags_siri_ai_add_modular_synth())
    }
    
    public func addAbyssSynth() throws {
        try check(status: ags_siri_ai_add_abyss_synth())
    }
    
    public func addSF2Synth() throws {
        try check(status: ags_siri_ai_add_sf2_synth())
    }
    
    public func addSFZSynth() throws {
        try check(status: ags_siri_ai_add_sfz_synth())
    }
    
    public func addAudiorec() throws {
        try check(status: ags_siri_ai_add_audiorec())
    }

    // MARK: - Editor

    public func showNotationEditor() throws {
        try check(status: ags_siri_ai_show_notation_editor())
    }

    public func showAutomationEditor() throws {
        try check(status: ags_siri_ai_show_automation_editor())
    }

    public func showWaveEditor() throws {
        try check(status: ags_siri_ai_show_wave_editor())
    }

    public func showTempoEditor() throws {
        try check(status: ags_siri_ai_show_tempo_editor())
    }
    
    // MARK: - Transport

    public func start() throws {
        try check(status: ags_siri_ai_start())
    }

    public func stop() throws {
        try check(status: ags_siri_ai_stop())
    }

    // MARK: - Tempo

    public func setTempo(bpm: Double) throws {
        guard bpm >= 1.0 && bpm <= 999.0 else {
            throw GSequencerSiriAIError.invalidArgument
        }

        try check(status: ags_siri_ai_set_tempo(bpm))
    }

    public func status() throws -> AgsSiriAIState {
        var app_status: (AgsSiriAIState);

        app_status = AgsSiriAIState(
                tempo: 120.0,
                playing: 0,
                connected: 0
                         );
        
        try check(status: ags_siri_ai_get_state(&app_status))

        
        return AgsSiriAIState(
            tempo: app_status.tempo,
            playing: app_status.playing,
            connected: app_status.connected
        )
    }
    
    // MARK: - C status conversion

    private func check(status: AgsSiriAIStatus) throws {
        switch status {
        case AGS_SIRI_AI_OK:
            return

        case AGS_SIRI_AI_NOT_CONNECTED:
            throw GSequencerSiriAIError.notConnected

        case AGS_SIRI_AI_INVALID_ARGUMENT:
            throw GSequencerSiriAIError.invalidArgument

        case AGS_SIRI_AI_ERROR:
            throw GSequencerSiriAIError.commandFailed

        default:
            throw GSequencerSiriAIError.unknownStatus(
                Int32(status.rawValue)
            )
        }
    }

    public func execute(command: String, parameters: [String: Any]) throws -> [String: Any]  {
        switch command.lowercased() {
        case "open":
            try open(filename: ((parameters["filename"] as? String) ?? "~/Music/GSequencer/workspace/default/gsequencer-default.xml"));
            
        case "save":
            try save()
            
        case "save-as":
            try save_as(filename: ((parameters["filename"] as? String) ?? "~/Music/GSequencer/workspace/default/gsequencer-default.xml"));
            
        case "export":
            try export()
            
        case "preferences":
            try preferences()
            
        case "about":
            try about()
            
        case "quit":
            try quit()

        case "add-panel":
            try addPanel();
            
        case "add-spectrometer":
            try addSpectrometer();
            
        case "add-equalizer":
            try addEqualizer();
            
        case "add-mixer":
            try addMixer();
            
        case "add-drum":
            try addDrum();
            
        case "add-hybrid-synth":
            try addHybridSynth();
            
        case "add-hybrid-fm-synth":
            try addHybridFMSynth();
            
        case "add-stargazer-synth":
            try addStargazerSynth();
            
        case "add-quantum-synth":
            try addQuantumSynth();
            
        case "add-raven-synth":
            try addRavenSynth();
            
        case "add-modular-synth":
            try addModularSynth();
            
        case "add-abyss-synth":
            try addAbyssSynth();
            
        case "add-sf2-synth":
            try addSF2Synth();
            
        case "add-sfz-synth":
            try addSFZSynth();
            
        case "add-audiorec":
            try addAudiorec();
            
        case "show-notation-editor":
            try showNotationEditor()
            
        case "show-automation-editor":
            try showAutomationEditor()
            
        case "show-wave-editor":
            try showWaveEditor()
            
        case "show-tempo-editor":
            try showTempoEditor()
            
        case "start":
            try start()
            
        case "stop":
            try stop()

        case "set-tempo":
            try setTempo(bpm: ((parameters["bpm"] as? Double) ?? 120.0))

        case "status":
            try status()
            
        default:
            throw GSequencerSiriAIBridgeError.invalidAction("unknown command")
        }

        return ["status": "ok"]
    }
}
