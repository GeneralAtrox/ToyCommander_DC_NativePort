#include "game.h"

/* Pauses a playing voice: stops every channel it has started and marks it paused. Only a playing voice is
 * affected; SoundVoice_Resume starts a paused one again. */
void SoundVoice_Pause(SoundVoice *v)
{
    s32 i;

    if (v->state != SOUND_VOICE_PLAYING) {
        return;
    }

    for (i = 0; i < v->part_count; i++) {
        if (v->handles[i] != -1) {
            SoundHandle_Stop((u32)v->handles[i]);
            v->handles[i] = -1;
        }
    }

    v->state = SOUND_VOICE_PAUSED;
}
