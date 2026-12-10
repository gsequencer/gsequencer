#include "AgsSiriAIC.h"

#include <stddef.h>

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
ags_siri_ai_pause(void)
{
  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_set_tempo(double bpm)
{
  if (bpm < 1.0 || bpm > 999.0) {
    return AGS_SIRI_AI_INVALID_ARGUMENT;
  }

  return AGS_SIRI_AI_NOT_CONNECTED;
}

AgsSiriAIStatus
ags_siri_ai_record(void)
{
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
