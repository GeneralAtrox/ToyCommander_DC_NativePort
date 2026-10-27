#include "game.h"

/* A random pitch step in -0x28..0x27 (kind 12) or -0x19..0x18 (other kinds): the low word of Shc_ModS32 less an offset. */
static s32 Sound_PitchStepRoll(s32 kind)
{
    s32 roll;
    s32 divisor;
    s32 offset;

    roll = rand();
    if (kind == 12) {
        divisor = 0x50;
        offset = 0x28;
    } else {
        divisor = 0x32;
        offset = 0x19;
    }
    return (s32)((u32)Shc_ModS32(divisor, roll) - (u32)offset);
}

/* Fills the position and velocity of an entity's sound, its positional flag and gain, and (when want_pitch is set)
 * its pitch from the unit's throttle. Returns 0 for a halted entity, which gets no output. */
s32 Sound_PosVehicle(void *arg, Vec3 *pos, Vec3 *vel, f32 *pitch, s32 *positional, s32 want_pitch, f32 *gain)
{
    Entity *entity = (Entity *)arg;
    RigidBody *body;
    f32 throttle;
    s32 steps;

    if ((entity->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }

    if (g_worldSoundsMuted == 0) {
        *gain = 1.0f;
    } else {
        *gain = 0.0f;
    }

    *positional = Entity_UsesPositionalSound(entity);

    body = entity->body;
    *pos = body->xform.pos;
    *vel = body->dyn.velocity;

    if (want_pitch == 0) {
        return 1;
    }

    if (entity->desc->kind <= 9) {
        *pitch = 0.0f;
        return 1;
    }

    throttle = entity->ext.unit->throttle.value;
    if (0.0f > throttle) {
        throttle = throttle * -0.5f;
    }

    if ((entity->state_flags & (ENTITY_STATE_PLAYER | ENTITY_STATE_FUEL_EMPTY)) ==
        (ENTITY_STATE_PLAYER | ENTITY_STATE_FUEL_EMPTY)) {
        steps = Sound_PitchStepRoll(entity->desc->kind);
        throttle = sh4_fmac(0.01f, (f32)steps, throttle);
        if (throttle > 1.0f) {
            throttle = 1.0f;
        } else if (0.0f > throttle) {
            throttle = 0.0f;
        }
    }

    *pitch = throttle;
    return 1;
}
