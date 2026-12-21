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

import AppIntents

@available(macOS 27.3, *)
struct GSequencerShortcuts: AppShortcutsProvider {

    static var appShortcuts: [AppShortcut] = [
	    AppShortcut(
		intent: SaveGSequencerIntent(),
            	phrases: [
                	 "Save \(.applicationName)",
                	 "Save file in \(.applicationName)",
                	 "Save project file of \(.applicationName)"
                ],
            	shortTitle: "Save",
            	systemImageName: "document.fill"
            ),
	    AppShortcut(
		intent: ExportGSequencerIntent(),
            	phrases: [
                	 "Export \(.applicationName)",
                	 "Show export of \(.applicationName)"
                ],
            	shortTitle: "Export",
            	systemImageName: "square.and.arrow.up"
            ),
	    AppShortcut(
		intent: AboutGSequencerIntent(),
            	phrases: [
                	 "About \(.applicationName)",
                	 "Show about dialog of \(.applicationName)"
                ],
            	shortTitle: "About",
            	systemImageName: "info.square"
            ),
	    AppShortcut(
		intent: SetGSequencerTempoIntent(),
            	phrases: [
                	 "Set tempo in \(.applicationName)",
                	 "Change tempo in \(.applicationName)"
            	],
            	shortTitle: "Set Tempo",
            	systemImageName: "metronome"
            ),
	    AppShortcut(
		intent: StartGSequencerIntent(),
            	phrases: [
                	 "Start \(.applicationName)",
                	 "Start playback in \(.applicationName)"
                ],
            	shortTitle: "Start Playback",
            	systemImageName: "play.fill"
            ),
	    AppShortcut(
		intent: StopGSequencerIntent(),
            	phrases: [
                	 "Stop \(.applicationName)",
                	 "Stop playback in \(.applicationName)"
                ],
            	shortTitle: "Stop Playback",
            	systemImageName: "stop.fill"
            ),
	    AppShortcut(
		intent: SetPositionGSequencerIntent(),
            	phrases: [
                	 "Position \(.applicationName)",
                	 "Position playback in \(.applicationName)"
                ],
            	shortTitle: "Position Playback",
            	systemImageName: "arrow.down.forward"
            )
	]
}
