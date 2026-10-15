#include "game.h"

/* Stops every sound voice that is paused. Voices are checked in table order. */
void Sound_StopPaused(void)
{
    s32 i;

    for (i = 0; i < SOUND_VOICE_COUNT; i++) {
        if (g_soundVoices[i].state == SOUND_VOICE_PAUSED) {
            SoundVoice_Stop(&g_soundVoices[i]);
        }
    }
}
