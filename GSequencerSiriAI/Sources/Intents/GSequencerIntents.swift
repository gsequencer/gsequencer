//
//  GSequencerIntents.swift
//  GSequencer
//
//  Created by Joël Krähemann on 09.12.2026.
//

import AppIntents

@available(macOS 27.3, *)
@AppIntent(.tool)
struct GSequencerStatusIntent: AppIntent {

    static let title: LocalizedStringResource =
        "Get GSequencer Status"

    func perform() async throws
        -> some IntentResult & ProvidesDialog {
        let result = try await GSequencerSiriAIBridge.shared.execute(
                         command: "status",
                         parameters: [:]
                     )
        
        return .result(
            dialog: "Status."
        )
    }
}

