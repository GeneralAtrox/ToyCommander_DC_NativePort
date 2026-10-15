#include "game.h"

/* Plays a sound at a locator's position, following it (the sound's position is read from the locator each time). */
s32 Locator_PlaySoundFollow(s32 locator_id, s32 sound)
{
    Transform *locator;
    const SoundDef *def;

    if (locator_id == 0 || sound == 0) {
        return 0;
    }
    locator = World_GetLocator(locator_id);
    def = World_GetSoundDef(sound);
    return Sound_Play(def, &locator->pos, SOUND_POS_LOCATOR, NULL, 0.0f, 0);
}
