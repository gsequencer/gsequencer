import AppIntents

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
    }
}
