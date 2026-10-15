#include "game.h"

/* Plays the cached sound in slot index: a non-positional sound at zero intensity, allowed to steal a voice. */
void Menu_PlayCachedSound(s32 index)
{
    const SoundDef *def = g_cachedSounds[index];

    Sound_Play(def, NULL, NULL, NULL, 0.0f, 1);
}
