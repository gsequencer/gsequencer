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

#include "AgsSiriAIC.h"
#include "ags_siri_bridge.h"

#include <ags/libags-log.h>

#include <stddef.h>

#include <unistd.h>

#include <sys/types.h>
#include <pwd.h>

#include <stdlib.h>
#include <stdatomic.h>

static GMainContext *main_context;
static GMainLoop *main_loop;
static GThread *main_loop_thread;

static AgsSiriBridge *siri_bridge = NULL;

static AgsLogger *logger = NULL;

static int main_loop_running = 0;

void*
ags_siri_ai_main_loop_thread(void *ptr)
{
  g_main_context_push_thread_default(main_context);

  main_loop = g_main_loop_new(main_context,
			      FALSE);

  atomic_store_explicit(&main_loop_running, 1, memory_order_release);
  
  g_main_loop_run(main_loop);

  g_main_loop_unref(main_loop);
  g_main_context_pop_thread_default(main_context);

  return(NULL);
}

void
ags_siri_ai_app_init(void)
{
  main_context = g_main_context_new();

  g_main_context_push_thread_default(main_context);

  main_loop = g_main_loop_new(main_context,
			      FALSE);

  g_main_loop_ref(main_loop);
}

void
ags_siri_ai_app_main_context_iteration(void)
{
  main_loop_running = 1;
  
  g_main_context_iteration(main_context,
			   FALSE);
}

void
ags_siri_ai_app_close(void)
{
  g_main_loop_unref(main_loop);

  g_main_context_unref(main_context);
}

void
ags_siri_ai_check_setup(void)
{
  struct passwd *pw;
  
  uid_t uid;
  
  gchar *log_filename;
  gchar *program_name;
  gchar *socket_path;
  gchar *env_str;

  gint timeout;

  /* timeout after 1 seconds */
  timeout = 0;
  
  while(main_loop_running == 0 && timeout < 2000){
    g_usleep(500);

    timeout++;
  }

  /* setup logger */
  if(logger == NULL){
    program_name = g_strdup("GSequencerIntents");
    
    env_str = getenv("GSEQUENCER_INTENTS_LOG");

    if(env_str != NULL){
      log_filename = g_strdup(env_str);
    }else{
      uid = getuid();
      pw = getpwuid(uid);

      log_filename = g_strdup_printf("%s/Library/Containers/com.gsequencer.GSequencer.GSequencerIntents/Data/ags-siri-ai.log",
				    pw->pw_dir);
    }
    
    logger = ags_logger_get_instance();
    
    ags_logger_set_targets(logger,
			   AGS_LOGGER_FILE_LOG);

    g_object_set(logger,
		 "program-name", program_name,
		 "filename", log_filename,
		 NULL);
  }

  /* setup IPC client */
  if(siri_bridge == NULL){
    if(main_loop_running != 0){
      siri_bridge = ags_siri_bridge_get_instance();
    }else{
      ags_siri_ai_logger_error("glib main context not initialized");
    }
  }
}

void
ags_siri_ai_logger_message(char *message)
{
  AgsLogger *logger;

  ags_siri_ai_check_setup();

  logger = ags_logger_get_instance();
  ags_logger_message(logger,
		     message);
}

void
ags_siri_ai_logger_info(char *message)
{
  AgsLogger *logger;

  ags_siri_ai_check_setup();

  logger = ags_logger_get_instance();
  ags_logger_info(logger,
		  message);
}

void
ags_siri_ai_logger_warning(char *message)
{
  AgsLogger *logger;

  ags_siri_ai_check_setup();

  logger = ags_logger_get_instance();
  ags_logger_warning(logger,
		     message);
}

void
ags_siri_ai_logger_critical(char *message)
{
  AgsLogger *logger;

  ags_siri_ai_check_setup();

  logger = ags_logger_get_instance();
  ags_logger_critical(logger,
		      message);
}

void
ags_siri_ai_logger_error(char *message)
{
  AgsLogger *logger;

  ags_siri_ai_check_setup();

  logger = ags_logger_get_instance();
  ags_logger_error(logger,
		   message);
}

AgsSiriAIStatus
ags_siri_ai_open(char *filename)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_open(ags_siri_bridge_get_instance(),
			  filename)){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_save(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_save(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_save_as(char *filename)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_save_as(ags_siri_bridge_get_instance(),
			     filename)){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_export(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_export(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_preferences(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_preferences(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_about(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_about(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_quit(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_quit(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_panel(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_panel(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_spectrometer(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_spectrometer(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_equalizer(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_equalizer(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_mixer(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_mixer(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_drum(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_drum(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_hybrid_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_hybrid_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_hybrid_fm_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_hybrid_fm_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_stargazer_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_stargazer_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_quantum_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_quantum_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_raven_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_raven_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_modular_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_modular_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_abyss_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_abyss_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_sf2_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_sf2_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_sfz_synth(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_sfz_synth(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_add_audiorec(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_add_audiorec(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_show_notation_editor(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_show_notation_editor(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_show_automation_editor(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_show_automation_editor(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_show_wave_editor(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_show_wave_editor(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_show_tempo_editor(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_show_tempo_editor(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_start(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_start(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_stop(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_stop(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_position(double position_tact, double position_beat)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_position(ags_siri_bridge_get_instance(), position_tact, position_beat)){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_set_loop(int do_loop)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_set_loop(ags_siri_bridge_get_instance(), do_loop)){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_loop_left(double position_tact, double position_beat)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_loop_left(ags_siri_bridge_get_instance(), position_tact, position_beat)){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_loop_right(double position_tact, double position_beat)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_loop_right(ags_siri_bridge_get_instance(), position_tact, position_beat)){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}


AgsSiriAIStatus
ags_siri_ai_set_tempo(double bpm)
{
  ags_siri_ai_check_setup();

  if(bpm < 1.0 || bpm > 240.0){
    return AGS_SIRI_AI_INVALID_ARGUMENT;
  }

  if(ags_siri_bridge_set_bpm(ags_siri_bridge_get_instance(),
			     bpm)){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_get_state(AgsSiriAIState *state)
{
  ags_siri_ai_check_setup();

  if(state == NULL) {
    return AGS_SIRI_AI_INVALID_ARGUMENT;
  }

  /*
  if(ags_siri_bridge_get_state(ags_siri_bridge_get_instance(),
			       state)){
    return(AGS_SIRI_AI_OK);
  }
  */
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_connect(void)
{
  ags_siri_ai_check_setup();

  if(ags_siri_bridge_connect(ags_siri_bridge_get_instance())){
    return(AGS_SIRI_AI_OK);
  }
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

void
ags_siri_ai_disconnect(void)
{
  ags_siri_ai_check_setup();

  ags_siri_bridge_disconnect(ags_siri_bridge_get_instance());
}
