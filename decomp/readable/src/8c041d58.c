#include "game.h"

/* Plays a sound with a random intensity from 0 to 0.99. The sound is placed at pos only when the entity uses
 * positional sound; nothing plays while world sounds are muted. */
void Entity_PlaySoundVaried(Entity *e, s32 sound, const Vec3 *pos)
{
    const SoundDef *def;
    const Vec3 *sound_pos;
    s32 percent;
    f32 intensity;

    if (g_worldSoundsMuted != 0) {
        return;
    }

    if (Entity_UsesPositionalSound(e) != 0) {
        sound_pos = pos;
    } else {
        sound_pos = NULL;
    }

    percent = (s32)Shc_ModS32(100, rand());
    intensity = (f32)percent * 0.01f;

    def = World_GetSoundDef(sound);
    Sound_Play(def, sound_pos, NULL, NULL, intensity, 1);
}
