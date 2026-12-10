import Foundation

public enum GSequencerSiriAIError: Error, LocalizedError {
    case notConnected
    case invalidArgument
    case commandFailed
    case unknownStatus(Int32)

    public var errorDescription: String? {
        switch self {
        case .notConnected:
            return "GSequencer is not connected."
        case .invalidArgument:
            return "Invalid GSequencer command argument."
        case .commandFailed:
            return "GSequencer command failed."
        case .unknownStatus(let status):
            return "Unknown GSequencer status: \(status)"
        }
    }
}
