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
import AgsSiriAIC

final class GSequencerMainWorker {
    private let queue = DispatchQueue(
        label: "com.gsequencer.GSequencer.GSequencerIntents.Dispatcher",
        qos: .background
    )

    private var timer: DispatchSourceTimer?

    func start(interval: TimeInterval = 0.001) {
        guard timer == nil else { return }

        let timer = DispatchSource.makeTimerSource(
            queue: queue
        )

        timer.schedule(
            deadline: .now(),
	    repeating: .milliseconds(1),
	    leeway: .microseconds(100)
        )

        timer.setEventHandler { [weak self] in
            self?.onTimeout()
        }

        self.timer = timer
        timer.resume()
    }

    func stop() {
        timer?.cancel()
        timer = nil
    }

    private func onTimeout() {
    	ags_siri_ai_app_main_context_iteration()
    }

    deinit {
    	ags_siri_ai_app_close()
	
        timer?.cancel()
    }
}
