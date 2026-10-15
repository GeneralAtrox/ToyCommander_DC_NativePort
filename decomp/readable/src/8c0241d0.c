#include "game.h"

/* Maps a cache key to its g_cachedSounds slot: keys 0x37..0x3b take slots 0..4, keys 0x85..0x87 take 5..7.
 * Returns -1 for any other key. */
static s32 soundCacheSlot(s32 key)
{
    if (key >= 0x37 && key <= 0x3b) {
        return key - 0x37;
    }
    if (key >= 0x85 && key <= 0x87) {
        return key - 0x85 + 5;
    }
    return -1;
}

/* Looks up sound_id (ids start at 1) and stores its SoundDef in the cache slot for key. Nothing is stored
 * for an invalid id or an unknown key. */
void Sound_CacheDef(s32 sound_id, s32 key)
{
    s32 slot;

    if (sound_id <= 0) {
        return;
    }
    slot = soundCacheSlot(key);
    if (slot < 0) {
        return;
    }
    g_cachedSounds[slot] = World_GetSoundDef(sound_id);
}
