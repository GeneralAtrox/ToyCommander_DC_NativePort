#include "game.h"

/* The voice playing under handle, or NULL for handle 0 and for a handle no voice holds. */
SoundVoice *Sound_FindVoice(s32 handle)
{
    s32 i;

    if (handle == 0) {
        return NULL;
    }
    for (i = 0; i < SOUND_VOICE_COUNT; i++) {
        if (g_soundVoices[i].handle == (u32)handle) {
            return &g_soundVoices[i];
        }
    }
    return NULL;
}
