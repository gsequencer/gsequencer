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
    int recording;
    int connected;
} AgsSiriAIState;

/* Playback control */
AgsSiriAIStatus ags_siri_ai_play(void);
AgsSiriAIStatus ags_siri_ai_stop(void);
AgsSiriAIStatus ags_siri_ai_pause(void);

/* Tempo control */
AgsSiriAIStatus ags_siri_ai_set_tempo(double bpm);

/* Recording control */
AgsSiriAIStatus ags_siri_ai_record(void);

/* Application state */
AgsSiriAIStatus ags_siri_ai_get_state(AgsSiriAIState *state);

/* Connection management */
AgsSiriAIStatus ags_siri_ai_connect(void);
void ags_siri_ai_disconnect(void);

#ifdef __cplusplus
}
#endif

#endif
