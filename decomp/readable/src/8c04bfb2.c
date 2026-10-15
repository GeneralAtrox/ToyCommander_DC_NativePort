#include "game.h"

/* Stores the sound enable flag; disabling sound also stops all playing sounds. */
void Sound_SetEnabled(s32 enabled)
{
    g_soundEnabled = (u32)enabled;
    if (enabled != 0) {
        return;
    }
    Sound_StopAll();
}
