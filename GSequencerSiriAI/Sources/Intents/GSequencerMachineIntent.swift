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

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerPanelIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Panel to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Panel to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-panel",
            parameters: [:]
        )

        return .result(
            dialog: "Panel added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerSpectrometerIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Spectrometer to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Spectrometer to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-spectrometer",
            parameters: [:]
        )

        return .result(
            dialog: "Spectrometer added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerEqualizerIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Equalizer to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Equalizer to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-equalizer",
            parameters: [:]
        )

        return .result(
            dialog: "Equalizer added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerMixerIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Mixer to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Mixer to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-mixer",
            parameters: [:]
        )

        return .result(
            dialog: "Mixer added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerDrumIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Drum to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Drum to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-drum",
            parameters: [:]
        )

        return .result(
            dialog: "Drum added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerHybridSynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Hybrid Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Hybrid Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-hybrid-synth",
            parameters: [:]
        )

        return .result(
            dialog: "Hybrid Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerHybridFMSynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Hybrid FM Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Hybrid FM Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-hybrid-fm-synth",
            parameters: [:]
        )

        return .result(
            dialog: "Hybrid FM Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerStargazerSynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Stargazer Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Stargazer Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-stargazer-synth",
            parameters: [:]
        )

        return .result(
            dialog: "Stargazer Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerQuantumSynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Quantum Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Quantum Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-quantum-synth",
            parameters: [:]
        )

        return .result(
            dialog: "Quantum Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerRavenSynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Raven Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Raven Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-raven-synth",
            parameters: [:]
        )

        return .result(
            dialog: "Raven Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerModularSynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Modular Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Modular Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-modular-synth",
            parameters: [:]
        )

        return .result(
            dialog: "Modular Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerAbyssSynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Abyss Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Abyss Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-abyss-synth",
            parameters: [:]
        )

        return .result(
            dialog: "Abyss Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerSF2SynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add SF2 Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new SF2 Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-sf2-synth",
            parameters: [:]
        )

        return .result(
            dialog: "SF2 Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerSFZSynthIntent: AppIntent {

    static let title: LocalizedStringResource = "Add SFZ Synth to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new SFZ Synth to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-sfz-synth",
            parameters: [:]
        )

        return .result(
            dialog: "SFZ Synth added to GSequencer."
        )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AddGSequencerAudiorecIntent: AppIntent {

    static let title: LocalizedStringResource = "Add Audiorec to GSequencer"

    static let description: IntentDescription = IntentDescription("Adds a new Audiorec to GSequencer.")

    init() {}

    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "add-audiorec",
            parameters: [:]
        )

        return .result(
            dialog: "Audiorec added to GSequencer."
        )
    }
}
