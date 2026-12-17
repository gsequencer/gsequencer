//
// GSequencer - Application Intents for GSequencer
//
// Copyright (C) 2026 Joël Krähemann
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
// See the GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.
//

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
