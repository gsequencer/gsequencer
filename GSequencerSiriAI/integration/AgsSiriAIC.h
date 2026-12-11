/* GSequencer - Advanced GTK Sequencer
 * Copyright (C) 2005-2026 Joël Krähemann
 *
 * This file is part of GSequencer.
 *
 * GSequencer is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * GSequencer is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GSequencer.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef __AGS_SIRI_AI_C_H__
#define __AGS_SIRI_AI_C_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    AGS_SIRI_AI_OK = 0,
    AGS_SIRI_AI_NOT_CONNECTED = 1,
    AGS_SIRI_AI_INVALID_ARGUMENT = 2,
    AGS_SIRI_AI_ERROR = 3
} AgsSiriAIStatus;

typedef struct {
    double tempo;
    int playing;
    int connected;
} AgsSiriAIState;

/* project control */
AgsSiriAIStatus ags_siri_ai_open(char *filename);

AgsSiriAIStatus ags_siri_ai_save(void);
AgsSiriAIStatus ags_siri_ai_save_as(char *filename);
  
AgsSiriAIStatus ags_siri_ai_export(void);

AgsSiriAIStatus ags_siri_ai_preferences(void);

AgsSiriAIStatus ags_siri_ai_about(void);

AgsSiriAIStatus ags_siri_ai_quit(void);
  
/* playback control */
AgsSiriAIStatus ags_siri_ai_play(void);
AgsSiriAIStatus ags_siri_ai_stop(void);

/* tempo control */
AgsSiriAIStatus ags_siri_ai_set_tempo(double bpm);

/* Application state */
AgsSiriAIStatus ags_siri_ai_get_state(AgsSiriAIState *state);

/* Connection management */
AgsSiriAIStatus ags_siri_ai_connect(void);
void ags_siri_ai_disconnect(void);

#ifdef __cplusplus
}
#endif

#endif
