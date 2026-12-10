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

    public func status() throws {
        var status: AgsSiriAIState = AgsSiriAIState()
        
        try check(status: ags_siri_ai_get_state(&status))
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
        case "play":
            try play()
            
        case "stop":
            try stop()

        case "setTempo":
            try setTempo(bpm: ((parameters["bpm"] as? Double) ?? 120.0))

        case "status":
            try status()
            
        default:
            throw GSequencerSiriAIBridgeError.invalidAction("unknown command")
        }

        return ["status": "ok"]
    }
}
