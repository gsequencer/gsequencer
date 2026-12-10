import Foundation

public enum GSequencerTransportState: Sendable {
    case stopped
    case playing
}

public struct GSequencerStatus: Sendable {
    public let transport: GSequencerTransportState
    public let tempo: Double

    public init(
        transport: GSequencerTransportState,
        tempo: Double
    ) {
        self.transport = transport
        self.tempo = tempo
    }
}
