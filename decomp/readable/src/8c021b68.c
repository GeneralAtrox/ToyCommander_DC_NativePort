#include "game.h"

/* Plays a sound at a locator's position. Nothing plays when either id is 0 or world sounds are muted. */
void Locator_PlaySound(s32 locator_id, s32 sound)
{
    Transform *locator;
    const SoundDef *def;

    if (locator_id == 0 || sound == 0) {
        return;
    }

    locator = World_GetLocator(locator_id);
    if (g_worldSoundsMuted != 0) {
        return;
    }

    def = World_GetSoundDef(sound);
    Sound_Play(def, &locator->pos, 0, 0, 0.0f, 1);
}
