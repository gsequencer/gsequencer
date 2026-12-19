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
import AgsSiriAIC

import Foundation

func resolveLogPath() -> String {
    let environment = ProcessInfo.processInfo.environment

    if let path = environment["GSEQUENCER_INTENTS_LOG"],
       !path.isEmpty {
        return path
    }

    return "./ags-siri-ai.log"
}

func resolveSocketPath() -> String {
    let environment = ProcessInfo.processInfo.environment

    if let path = environment["GSEQUENCER_IPC_SOCKET"],
       !path.isEmpty {
        return path
    }

    return "./siri-ai.sock"
}

func resolveChdir() -> String? {
    let environment = ProcessInfo.processInfo.environment

    // 1. Explicit environment override
    if let path = environment["GSEQUENCER_INTENTS_CHDIR"],
       !path.isEmpty {
        return path
    }

    // 2. Shared configuration
    guard let container = FileManager.default
        .containerURL(
            forSecurityApplicationGroupIdentifier:
                "8527HF78YR.com.gsequencer.GSequencer"
        ) else {
        return nil
    }

    let config = container

    return try? String(contentsOf: config, encoding: .utf8)
}

@main
struct GSequencerIntentsExtension: AppIntentsExtension {
    init() {
        print("GSequencer App Intents extension initialized")

	var log_filename: String = resolveLogPath()

	var program_name: String = "GSequencerIntents"
	
	var message: String = "GSequencerIntents launched"
	
	var working_dir: String? = resolveChdir()

	if let working_dir {
	   FileManager.default.changeCurrentDirectoryPath(working_dir)
	}
	
	var log_filename_cstr: [CChar] = Array(log_filename.utf8CString)
	var program_cstr: [CChar] = Array(program_name.utf8CString)
	
	ags_siri_ai_setup_logger_instance(&log_filename_cstr,
					  &program_cstr)

	var message_cstr: [CChar] = Array(message.utf8CString)
	
	ags_siri_ai_logger_message(&message_cstr)

    }
}
