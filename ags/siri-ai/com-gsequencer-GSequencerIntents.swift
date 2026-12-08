import AppIntents
import Foundation

struct SetGSequencerTempoIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Set GSequencer Tempo [BPM]"

    static var description: IntentDescription =
        "Changes the tempo in BPM of GSequencer."

    @Parameter(title: "Tempo")
    var bpm: Double

    func perform() async throws -> some IntentResult {

        let controller =
            AgsSiriController.sharedController()

        var error: NSError?

        let success = controller.setTempo(
            bpm,
            error: &error
        )

        guard success else {
            throw error ?? NSError(
                domain: "GSequencer",
                code: 1003
            )
        }

        return .result(
            dialog: "Tempo changed to \(bpm) BPM."
        )
    }
}

struct OpenGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Open GSequencer File"

    static var description: IntentDescription =
        "Open the file of GSequencer."

    @Parameter(title: "Open")
    var filname: String = nil

    func perform() async throws -> some IntentResult {

        let controller =
            AgsSiriController.sharedController()

        var error: NSError?

        let success = controller.open(
            filename,
            error: &error
        )

        guard success else {
            throw error ?? NSError(
                domain: "GSequencer",
                code: 1004
            )
        }

        return .result(
            dialog: "File opened from \(filename) location."
        )
    }
}

struct SaveGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Save GSequencer File"

    static var description: IntentDescription =
        "Save the file of GSequencer."

    @Parameter(title: "Save")
    func perform() async throws -> some IntentResult {

        let controller =
            AgsSiriController.sharedController()

        var error: NSError?

        let success = controller.save(
            error: &error
        )

        guard success else {
            throw error ?? NSError(
                domain: "GSequencer",
                code: 1005
            )
        }

        return .result(
            dialog: "File saved at \(filename) location."
        )
    }
}

struct SaveAsGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Save-as GSequencer File"

    static var description: IntentDescription =
        "Save-as the file of GSequencer."

    @Parameter(title: "Save-as")
    var filname: String = nil

    func perform() async throws -> some IntentResult {

        let controller =
            AgsSiriController.sharedController()

        var error: NSError?

        let success = controller.save_as(
            filename,
            error: &error
        )

        guard success else {
            throw error ?? NSError(
                domain: "GSequencer",
                code: 1006
            )
        }

        return .result(
            dialog: "File saved as at \(filename) location."
        )
    }
}

struct ExportGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Export PCM Audio Data From GSequencer To File"

    static var description: IntentDescription =
        "Export PCM audio data from GSequencer to file."

    @Parameter(title: "Export")
    func perform() async throws -> some IntentResult {

        let controller =
            AgsSiriController.sharedController()

        var error: NSError?

        let success = controller.export(
            error: &error
        )

        guard success else {
            throw error ?? NSError(
                domain: "GSequencer",
                code: 1007
            )
        }

        return .result(
            dialog: "File export at \(filename) location."
        )
    }
}

struct AboutGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "About GSequencer"

    static var description: IntentDescription =
        "About GSequencer."

    @Parameter(title: "About")
    func perform() async throws -> some IntentResult {

        let controller =
            AgsSiriController.sharedController()

        var error: NSError?

        let success = controller.about(
            error: &error
        )

        guard success else {
            throw error ?? NSError(
                domain: "GSequencer",
                code: 1008
            )
        }

        return .result(
            dialog: "File about at \(filename) location."
        )
    }
}

struct QuitGSequencerIntent: AppIntent {

    static var title: LocalizedStringResource =
        "Quit GSequencer"

    static var description: IntentDescription =
        "Quit GSequencer."

    @Parameter(title: "Quit")
    func perform() async throws -> some IntentResult {

        let controller =
            AgsSiriController.sharedController()

        var error: NSError?

        let success = controller.quit(
            error: &error
        )

        guard success else {
            throw error ?? NSError(
                domain: "GSequencer",
                code: 1009
            )
        }

        return .result(
            dialog: "File quit at \(filename) location."
        )
    }
}
