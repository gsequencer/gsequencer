import AppIntents
import Foundation

struct ShowNotationGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show notation in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show notation in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "show-notation-editor",
            parameters: [:]
        )

        return .result(
            dialog: "Editor shows notation."
        )
    }
}

struct ShowAutomationGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show automation in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show automation in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "show-automation-editor",
            parameters: [:]
        )

        return .result(
            dialog: "Editor shows automation."
        )
    }
}

struct ShowWaveGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show wave in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show wave in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "show-wave-editor",
            parameters: [:]
        )

        return .result(
            dialog: "Editor shows wave."
        )
    }
}

struct ShowTempoGSequencerEditorIntent: AppIntent {

    static let title: LocalizedStringResource = "Show tempo in GSequencer Editor"

    static let description: IntentDescription = IntentDescription("Show tempo in the editor of GSequencer.")

    init() {}
    
    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "show-tempo-editor",
            parameters: [:]
        )

        return .result(
            dialog: "Editor shows tempo."
        )
    }
}
