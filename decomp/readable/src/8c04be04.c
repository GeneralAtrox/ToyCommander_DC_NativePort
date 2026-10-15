#include "game.h"

/* Updates every sound voice against the listeners, then the sound channels. */
void Sound_UpdateMulti(Transform **listeners, s32 count)
{
    s32 i;

    for (i = 0; i < SOUND_VOICE_COUNT; i++) {
        SoundVoice_UpdateMulti(&g_soundVoices[i], listeners, count);
    }

    SoundChan_Update();
}
