import AppIntents

@available(macOS 13, *)
struct GSequencerShortcuts: AppShortcutsProvider {

    static var appShortcuts: [AppShortcut] {
        AppShortcut(
            intent: SetGSequencerTempoIntent(),
            phrases: [
                "Set tempo in \(.applicationName)",
                "Change tempo in \(.applicationName)"
            ],
            shortTitle: "Set Tempo",
            systemImageName: "metronome"
        )
	
	AppShortcut(
            intent: StartGSequencerIntent(),
            phrases: [
                "Start \(.applicationName)",
                "Start playback in \(.applicationName)"
            ],
            shortTitle: "Start Playback",
            systemImageName: "play.fill"
        )
	
	AppShortcut(
            intent: StopGSequencerIntent(),
            phrases: [
                "Stop \(.applicationName)",
                "Stop playback in \(.applicationName)"
            ],
            shortTitle: "Stop Playback",
            systemImageName: "stop.fill"
        )

    }
}
