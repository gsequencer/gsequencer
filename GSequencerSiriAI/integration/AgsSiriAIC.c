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

#include <stddef.h>

AgsSiriAIStatus
ags_siri_ai_open(char *filename)
{
  //TODO:JK: implement me
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_save(void)
{
  //TODO:JK: implement me
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_save_as(char *filename)
{
  //TODO:JK: implement me
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_export(void)
{
  //TODO:JK: implement me
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_preferences(void)
{
  //TODO:JK: implement me
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_about(void)
{
  //TODO:JK: implement me
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_quit(void)
{
  //TODO:JK: implement me
  
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_play(void)
{
  /* TODO: Dispatch play command to GSequencer. */
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_stop(void)
{
  /* TODO: Dispatch stop command to GSequencer. */
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_set_tempo(double bpm)
{
  if (bpm < 1.0 || bpm > 240.0) {
    return AGS_SIRI_AI_INVALID_ARGUMENT;
  }

  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_get_state(AgsSiriAIState *state)
{
  if (state == NULL) {
    return AGS_SIRI_AI_INVALID_ARGUMENT;
  }

  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_connect(void)
{
  return AGS_SIRI_AI_NOT_CONNECTED;
}

void
ags_siri_ai_disconnect(void)
{
}
