import AppIntents
import Foundation

struct StartGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Start GSequencer Playback"

    static var description: IntentDescription =
        "Start the playback of GSequencer."

    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "start",
                         parameters: [:]
                     )
        
        return .result(
                   dialog: "Playback started."
               )
    }
}

struct StopGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Stop GSequencer Playback"

    static var description: IntentDescription =
        "Stop the playback of GSequencer."

    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "stop",
                         parameters: [:]
                     )
        
        return .result(
                   dialog: "Playback stopped."
               )
    }
}
