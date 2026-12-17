import AppIntents
import Foundation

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
        guard bpm >= 20 && bpm <= 240 else {
            throw GSequencerSiriAIBridgeError.executionFailed(
                code: 1001
            )
        }

        let result = try await GSequencerSiriAIBridge.shared.execute(
            command: "set-tempo",
            parameters: [
                "bpm": String(bpm)
            ]
        )

        return .result(
            dialog: "Tempo changed to \(bpm) BPM."
        )
    }
}
