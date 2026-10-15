#include "game.h"

/* Pauses every sound voice, in order. */
void Sound_PauseAll(void)
{
    s32 index;

    for (index = 0; index < SOUND_VOICE_COUNT; index++) {
        SoundVoice_Pause(&g_soundVoices[index]);
    }
}
