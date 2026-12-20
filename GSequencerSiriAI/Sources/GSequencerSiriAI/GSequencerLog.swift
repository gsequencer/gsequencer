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

func gsequencerLogMessage(str: String) {
     var cstr: [CChar] = Array(str.utf8CString)

     ags_siri_ai_logger_message(&cstr)
}

func gsequencerLogInfo(str: String) {
     var cstr: [CChar] = Array(str.utf8CString)

     ags_siri_ai_logger_info(&cstr)
}

func gsequencerLogWarning(str: String) {
     var cstr: [CChar] = Array(str.utf8CString)

     ags_siri_ai_logger_warning(&cstr)
}

func gsequencerLogCritical(str: String) {
     var cstr: [CChar] = Array(str.utf8CString)

     ags_siri_ai_logger_critical(&cstr)
}

func gsequencerLogError(str: String) {
     var cstr: [CChar] = Array(str.utf8CString)

     ags_siri_ai_logger_error(&cstr)
}
