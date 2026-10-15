#include "game.h"

/* Plays the projectile's expire effect and sound, and stops its loop sound. */
void Projectile_PlayExpireFx(Projectile *p)
{
    s32 effect_id;
    s32 sound_id;
    const EffectDef *effect;
    const SoundDef *sound;

    effect_id = WeaponDef_GetExpireFx(p->def, p->level);
    if (effect_id != 0) {
        effect = World_GetEffectDef(effect_id);
        (void)Effect_Spawn(effect, 0, &p->xform, NULL, 0, 0, NULL);
    }

    if (p->loop_sound != 0) {
        Sound_Stop(p->loop_sound);
        p->loop_sound = 0;
    }

    sound_id = WeaponDef_GetExpireSound(p->def, p->level);
    if (sound_id != 0 && g_worldSoundsMuted == 0) {
        sound = World_GetSoundDef(sound_id);
        (void)Sound_Play(sound, &p->xform.pos, NULL, NULL, 0.0f, 1);
    }
}
