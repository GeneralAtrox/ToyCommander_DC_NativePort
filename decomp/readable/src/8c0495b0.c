#include "game.h"

/* Float to u32 as the compiler emits it: values above 2^31 wrap through a signed truncation. */
static u32 FloatToU32(f32 value)
{
    if (value > 2147483648.0f) {
        value = value + -4294967296.0f;
    }
    return (u32)sh4_ftrc(value);
}

/* u32 to float as the compiler emits it: a signed conversion corrected by 2^32 when the top bit is set. */
static f32 U32ToFloat(u32 value)
{
    f32 result = (f32)(s32)value;

    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Rumbles the pad of each player among a and b on an impact. The impact is the normal component of the
 * relative velocity, clamped to 1 and scaled to 0..100; Math_LerpProgress maps that to the rumble power. */
void Collision_RumbleOnImpact(const CollContact *contact, Entity *a, Entity *b, const Vec3 *vel_a, const Vec3 *vel_b)
{
    f32 normal_speed;
    f32 impact;
    u32 percent;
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
    /* 0x3dcccccc: one ulp below 0.1f */
    if (0.099999994f > impact) {
        return;
    }
    if (impact > 1.0f) {
        impact = 1.0f;
    }

    percent = FloatToU32(impact * 100.0f);
    power = FloatToU32(Math_LerpProgress(1.0f, 7.0f, 100.0f, U32ToFloat(percent)));

    if (a->state_flags & ENTITY_STATE_PLAYER) {
        UnitExt *unit = a->ext.unit;

        if (unit->no_rumble != 0) {
            return;
        }
        Rumble_Start(unit->player->port, (s32)power, 0x14, 0x4b, 4);
    }
    if (b->state_flags & ENTITY_STATE_PLAYER) {
        UnitExt *unit = b->ext.unit;

        if (unit->no_rumble != 0) {
            return;
        }
        Rumble_Start(unit->player->port, (s32)power, 0x14, 0x4b, 4);
    }
}
