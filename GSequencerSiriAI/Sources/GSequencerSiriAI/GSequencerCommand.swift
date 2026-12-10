import Foundation

enum GSequencerOperation: String, Codable {
    case play = "transport.play"
    case stop = "transport.stop"
    case forward = "transport.forward"
    case backwards = "transport.backwards"
    case setTempo = "tempo.set"
    case openProject = "project.open"
    case saveProject = "project.save"
    case saveAsProject = "project.saveAs"
    case exportProject = "project.export"
    case aboutProject = "project.about"
    case quit = "project.quit"
    case status = "application.status"
}

struct GSequencerRequest: Codable {
    let version: Int
    let requestID: UUID
    let operation: GSequencerOperation
    let parameters: [String: String]
}

struct GSequencerResponse: Codable {
    let version: Int
    let requestID: UUID
    let accepted: Bool
    let executed: Bool
    let message: String
}
