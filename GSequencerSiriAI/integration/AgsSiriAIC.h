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

void ags_siri_ai_app_init(void);
void ags_siri_ai_app_main_context_iteration(void);
void ags_siri_ai_app_close(void);

void ags_siri_ai_check_setup(void);

void ags_siri_ai_logger_message(char *message);  
void ags_siri_ai_logger_info(char *message);  
void ags_siri_ai_logger_warning(char *message);  
void ags_siri_ai_logger_critical(char *message);  
void ags_siri_ai_logger_error(char *message);  

/* project control */
AgsSiriAIStatus ags_siri_ai_open(char *filename);

AgsSiriAIStatus ags_siri_ai_save(void);
AgsSiriAIStatus ags_siri_ai_save_as(char *filename);
  
AgsSiriAIStatus ags_siri_ai_export(void);

AgsSiriAIStatus ags_siri_ai_preferences(void);

AgsSiriAIStatus ags_siri_ai_about(void);

AgsSiriAIStatus ags_siri_ai_quit(void);

/* add machine */
AgsSiriAIStatus ags_siri_ai_add_panel(void);

AgsSiriAIStatus ags_siri_ai_add_spectrometer(void);

AgsSiriAIStatus ags_siri_ai_add_equalizer(void);

AgsSiriAIStatus ags_siri_ai_add_mixer(void);

AgsSiriAIStatus ags_siri_ai_add_drum(void);

AgsSiriAIStatus ags_siri_ai_add_hybrid_synth(void);

AgsSiriAIStatus ags_siri_ai_add_hybrid_fm_synth(void);

AgsSiriAIStatus ags_siri_ai_add_stargazer_synth(void);

AgsSiriAIStatus ags_siri_ai_add_quantum_synth(void);

AgsSiriAIStatus ags_siri_ai_add_raven_synth(void);

AgsSiriAIStatus ags_siri_ai_add_modular_synth(void);

AgsSiriAIStatus ags_siri_ai_add_abyss_synth(void);

AgsSiriAIStatus ags_siri_ai_add_sf2_synth(void);
  
AgsSiriAIStatus ags_siri_ai_add_sfz_synth(void);

AgsSiriAIStatus ags_siri_ai_add_audiorec(void);

/* editor control */
AgsSiriAIStatus ags_siri_ai_show_notation_editor(void);
  
AgsSiriAIStatus ags_siri_ai_show_automation_editor(void);
  
AgsSiriAIStatus ags_siri_ai_show_wave_editor(void);
  
AgsSiriAIStatus ags_siri_ai_show_tempo_editor(void);
  
/* transport control */
AgsSiriAIStatus ags_siri_ai_start(void);
AgsSiriAIStatus ags_siri_ai_stop(void);

AgsSiriAIStatus ags_siri_ai_position(double position_tact, double position_beat);

AgsSiriAIStatus ags_siri_ai_set_loop(int do_loop);

AgsSiriAIStatus ags_siri_ai_loop_left(double position_tact, double position_beat);
AgsSiriAIStatus ags_siri_ai_loop_right(double position_tact, double position_beat);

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
