import AppIntents
import Foundation

@available(macOS 27.3, *)
@AppIntent(.tool)
struct OpenGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Open GSequencer File"

    static var description: IntentDescription =
        "Open the file of GSequencer."

    @Parameter(title: "Filename")
    var filename: String?

    func perform() async throws -> some IntentResult {
        var params: [String: Any] = [:]

        if let filename {
            params["filename"] = filename
        }
        
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "open",
                         parameters: params
                     )
        
        return .result(
                   dialog: "File opened from \(filename) location."
               )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct SaveGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Save GSequencer File"

    static var description: IntentDescription =
        "Save the file of GSequencer."

    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "save",
                         parameters: [:]
                     )
        
        return .result(
                   dialog: "File saved."
               )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct SaveAsGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Save GSequencer File as"

    static var description: IntentDescription =
        "Save the file of GSequencer as."

    @Parameter(title: "Filename")
    var filename: String?
    
    func perform() async throws -> some IntentResult {
        var params: [String: Any] = [:]

        if let filename {
            params["filename"] = filename
        }
        
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "save-as",
                         parameters: params
                     )
        
        return .result(
                   dialog: "File saved as \(filename)."
               )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct ExportGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Export PCM Audio Data From GSequencer To File"

    static var description: IntentDescription =
        "Export PCM audio data from GSequencer to file."

    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "export",
                         parameters: [:]
                     )
        
        return .result(
                   dialog: "PCM audio data export."
               )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct AboutGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "About GSequencer"

    static var description: IntentDescription =
        "About GSequencer."

    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "about",
                         parameters: [:]
                     )
        
        return .result(
                   dialog: "About GSequencer."
               )
    }
}

@available(macOS 27.3, *)
@AppIntent(.tool)
struct QuitGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Quit GSequencer"

    static var description: IntentDescription =
        "Quit GSequencer."

    func perform() async throws -> some IntentResult {
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "quit",
                         parameters: [:]
                     )
        
        return .result(
                   dialog: "Application quit."
               )
    }
}
