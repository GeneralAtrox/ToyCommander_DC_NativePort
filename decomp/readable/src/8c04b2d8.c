#include "game.h"

/* Counts the sound voices that are not free. */
s32 Sound_CountVoices(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < SOUND_VOICE_COUNT; i++) {
        if (g_soundVoices[i].state != SOUND_VOICE_FREE) {
            count++;
        }
    }

    return count;
}
