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
    
    // MARK: - Transport

    public func play() throws {
        try check(status: ags_siri_ai_play())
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
            
        case "play":
            try play()
            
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
