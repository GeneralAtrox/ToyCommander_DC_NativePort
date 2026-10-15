#include "game.h"

/* Stops every sound voice, then frees the sound channels. */
void Sound_StopAll(void)
{
    s32 i;

    for (i = 0; i < SOUND_VOICE_COUNT; i++) {
        SoundVoice_Stop(&g_soundVoices[i]);
    }
    SoundChan_FreeAll();
}
