#include "game.h"

/* Clears the sign bit, as the SH-4 fabs does, so a NaN keeps its payload. */
static f32 fabs_f32(f32 x)
{
    union {
        u32 bits;
        f32 value;
    } v;

    v.value = x;
    v.bits &= 0x7fffffffu;
    return v.value;
}

/* A unit under a controller (its meter is shown) makes impact sounds. */
static s32 Contact_IsControlledUnit(const Entity *e)
{
    if ((e->state_flags & ENTITY_STATE_STEERED) == 0) {
        return 0;
    }
    return e->ext.unit->meter_shown > 0;
}

/* Plays the impact sound of a contact between two bodies when one is a controlled unit and the speed along the
 * contact normal is high enough. Returns 1 when sounds are muted or one was started, 0 otherwise. */
s32 Contact_PlayImpactSound(const Contact *c, Entity *a, Entity *b, const Vec3 *vel_a, const Vec3 *vel_b)
{
    Vec3 rel_vel;
    f32 normal_speed;
    f32 intensity;
    const Vec3 *pos;
    Entity *source;
    const SoundDef *def;

    if (g_worldSoundsMuted != 0) {
        return 1;
    }

    rel_vel.x = vel_a->x - vel_b->x;
    rel_vel.y = vel_a->y - vel_b->y;
    rel_vel.z = vel_a->z - vel_b->z;
    normal_speed = fabs_f32(Vec3_Dot(&rel_vel, &c->normal));

    /* 0.099999994f is the float 0x3dcccccc, the threshold the original uses. */
    if (0.099999994f > normal_speed) {
        return 0;
    }

    if (normal_speed > 0.7f) {
        intensity = 1.0f;
    } else {
        intensity = normal_speed * 1.4285713f;
    }

    if (Contact_IsControlledUnit(a)) {
        source = a;
    } else if (Contact_IsControlledUnit(b)) {
        source = b;
    } else {
        return 0;
    }

    /* A source that is not positional plays without a position. */
    pos = &c->point;
    if (Entity_UsesPositionalSound(source) == 0) {
        pos = NULL;
    }

    def = World_GetSoundDef(SOUND_UNIT_IMPACT);
    Sound_Play(def, pos, NULL, NULL, intensity, 1);
    return 1;
}
