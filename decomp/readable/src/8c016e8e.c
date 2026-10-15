#include "game.h"

/* Plays a projectile's impact effect and impact sound at pos, stops its loop sound, and plays the weapon's hit
 * sound when a steered player unit is struck. */
void Projectile_PlayImpactFx(Projectile *p, Entity *hit, const Vec3 *pos)
{
    Transform origin;
    s32 effect_id;
    s32 sound_id;
    s32 hit_sound_id;
    s32 shc_result;
    f32 intensity;

    effect_id = WeaponDef_GetImpactFx(p->def, p->level);
    if (effect_id != 0) {
        origin.pos = *pos;
        Mat3_SetScale(&origin.rot, 1.0f);
        Effect_Spawn(World_GetEffectDef(effect_id), 0, &origin, NULL, 0, 0, NULL);
    }

    if (p->loop_sound != 0) {
        Sound_Stop(p->loop_sound);
        p->loop_sound = 0;
    }

    sound_id = WeaponDef_GetImpactSound(p->def, p->level);
    if (sound_id != 0 && g_worldSoundsMuted == 0) {
        Sound_Play(World_GetSoundDef(sound_id), pos, NULL, NULL, 0.0f, 1);
    }

    if (hit != NULL && (hit->state_flags & ENTITY_STATE_STEERED) != 0
        && (hit->state_flags & ENTITY_STATE_PLAYER) != 0) {
        hit_sound_id = WeaponDef_GetHitSound(p->def, p->level);
        if (hit_sound_id != 0 && g_worldSoundsMuted == 0) {
            (void)rand();
            shc_result = (s32)Shc_ModS32((s32)(uintptr_t)p->def, p->level);
            intensity = (f32)shc_result * 0.01f;
            Sound_Play(World_GetSoundDef(hit_sound_id), pos, NULL, NULL, intensity, 1);
        }
    }
}
