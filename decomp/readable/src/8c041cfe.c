#include "game.h"

/* Plays a sound: at pos when given and the entity's sound is positional, else unpositioned. Returns the voice
 * handle, or 0 when world sounds are muted or nothing was played. */
s32 Entity_PlaySoundAt(Entity *e, s32 sound, const Vec3 *pos)
{
    const SoundDef *def;
    const Vec3 *play_pos = NULL;
    s32 handle;

    if (g_worldSoundsMuted != 0) {
        return 0;
    }
    if (pos != NULL && Entity_UsesPositionalSound(e) != 0) {
        play_pos = pos;
    }
    def = World_GetSoundDef(sound);
    handle = Sound_Play(def, play_pos, NULL, NULL, 0.0f, 1);
    sh4_set_r(5, (u32)handle);
    return handle;
}
