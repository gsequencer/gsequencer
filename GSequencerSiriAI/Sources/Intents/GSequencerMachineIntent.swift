import AppIntents
import Foundation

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
