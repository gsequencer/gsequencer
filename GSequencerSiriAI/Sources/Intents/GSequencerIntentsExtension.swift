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

@main
struct GSequencerIntentsExtension: AppIntentsExtension {
    init() {
	var filename: String = "./ags-siri-ai.log"

	var program_name: String = "GSequencerIntents"
	
	var message: String = "GSequencerIntents launched"
	
        print("GSequencer App Intents extension initialized")

	let containerURL = FileManager.default.containerURL(
	   forSecurityApplicationGroupIdentifier: "8527HF78YR.com.gsequencer.GSequencer"
	 )
	    
	if let containerURL = containerURL {
	  FileManager.default.changeCurrentDirectoryPath(containerURL.path)
	} else {
	  NSLog("Container URL is unavailable")
	}
	
	var filename_cstr: [CChar] = Array(filename.utf8CString)
	var program_cstr: [CChar] = Array(program_name.utf8CString)
	
	ags_siri_ai_setup_logger_instance(&filename_cstr,
					  &program_cstr)

	var message_cstr: [CChar] = Array(message.utf8CString)
	
	ags_siri_ai_logger_message(&message_cstr)

    }
}
