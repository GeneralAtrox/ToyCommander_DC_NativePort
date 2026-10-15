#include "game.h"

/* Adds 0.5 to a positive value, then truncates to s32 (the rounding of the rumble levels). */
static s32 RoundHalfUpToS32(f32 value)
{
    if (value > 0.0f) {
        value = value + 0.5f;
    }
    return sh4_ftrc(value);
}

/* Rumbles the pad of each player among a and b on an impact. The impact is the normal component of the
 * relative velocity, clamped to 1 and scaled to 0..100; Math_LerpProgress maps that to the rumble power. */
void Collision_RumbleOnImpact(const CollContact *contact, Entity *a, Entity *b, const Vec3 *vel_a, const Vec3 *vel_b)
{
    f32 normal_speed;
    f32 impact;
    f32 scaled;
    s32 level_int;
    f32 level;
    f32 pulse;
    u32 power;

    if (g_gameMode != 0) {
        return;
    }
    if (!(a->state_flags & ENTITY_STATE_PLAYER) && !(b->state_flags & ENTITY_STATE_PLAYER)) {
        return;
    }

    VecAcc_Load(vel_a);
    VecAcc_Sub(vel_b);
    normal_speed = VecAcc_Dot(&contact->normal);

    impact = (normal_speed < 0.0f) ? -normal_speed : normal_speed;
    if (impact < 0.1f) {
        return;
    }
    if (impact > 1.0f) {
        impact = 1.0f;
    }

    scaled = impact * 100.0f;
    level_int = RoundHalfUpToS32(scaled);
    level = (f32)level_int;
    if (level_int < 0) {
        level = level + 4294967296.0f;
    }

    pulse = Math_LerpProgress(1.0f, 0.0f, 100.0f, level);
    power = (u32)RoundHalfUpToS32(pulse);

    if (a->state_flags & ENTITY_STATE_PLAYER) {
        UnitExt *unit = a->ext.unit;

        if (unit->no_rumble != 0) {
            return;
        }
        Rumble_Start(unit->player->port, power, 0x14, 0x4b, 0);
    }
    if (b->state_flags & ENTITY_STATE_PLAYER) {
        UnitExt *unit = b->ext.unit;

        if (unit->no_rumble != 0) {
            return;
        }
        Rumble_Start(unit->player->port, power, 0x14, 0x4b, 0);
    }
}
