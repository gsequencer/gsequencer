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
import AppIntents
import AgsSiriAIC

import Foundation

func resolveLogPath() -> String {
    let environment = ProcessInfo.processInfo.environment

    if let path = environment["GSEQUENCER_INTENTS_LOG"],
       !path.isEmpty {
        return path
    }

    let homePath = NSHomeDirectory()

    let path = homePath.append("/Library/Containers/com.gsequencer.GSequencer.GSequencerIntents/Data

    try FileManager.default.createDirectory(
    	atPath: path,
	withIntermediateDirectories: true,
	attributes: nil
    )

    return homePath.append("/Library/Containers/com.gsequencer.GSequencer.GSequencerIntents/Data/ags-siri-ai.log")
}

func resolveSocketPath() -> String {
    let environment = ProcessInfo.processInfo.environment

    if let path = environment["GSEQUENCER_IPC_SOCKET"],
       !path.isEmpty {
        return path
    }

    let homePath = NSHomeDirectory()
    
    return homePath.append("/Library/Group Containers/group.com.gsequencer.GSequencer/Library/Caches/siri-ai.sock")
}

func resolveChdir() -> String {
    let environment = ProcessInfo.processInfo.environment

    if let path = environment["GSEQUENCER_INTENTS_CHDIR"],
       !path.isEmpty {
        return path
    }

    let homePath = NSHomeDirectory()
    
    return homePath.append("/Library/Containers/com.gsequencer.GSequencer.GSequencerIntents")    
}

@main
struct GSequencerIntentsExtension: AppIntentsExtension {
    init() {
        print("GSequencer App Intents extension initialized")

	var log_filename: String = resolveLogPath()

	var program_name: String = "GSequencerIntents"
	
	var working_dir: String = resolveChdir()

	// change directory
	FileManager.default.changeCurrentDirectoryPath(working_dir)

	// setup logger
	var log_filename_cstr: [CChar] = Array(log_filename.utf8CString)
	var program_cstr: [CChar] = Array(program_name.utf8CString)
	
	ags_siri_ai_setup_logger_instance(&log_filename_cstr,
					  &program_cstr)

	// log
	var message: String = "GSequencer's App Intents extension GSequencerIntents launched"
	
	var message_cstr: [CChar] = Array(message.utf8CString)
	
	ags_siri_ai_logger_message(&message_cstr)

    }
}
