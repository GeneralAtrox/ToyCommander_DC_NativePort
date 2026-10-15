#include "game.h"

/* Position source for a unit's engine sound (arg is the Entity). The sound is silent while the entity is halted or
 * not in bonus time; its pitch rises from 0 to 1 over the engine's duration after the bonus time started. */
s32 Sound_PosUnit(void *arg, Vec3 *pos, Vec3 *vel, f32 *pitch, s32 *positional, s32 want_pitch, f32 *gain)
{
    Entity *entity = (Entity *)arg;
    RigidBody *body;
    UnitExt *unit;
    UnitDef *def;
    const UnitEngineFx *engine;
    s32 duration;
    s32 elapsed;

    if ((entity->state_flags & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }
    if ((entity->state_flags & ENTITY_STATE_BONUS_TIME) == 0) {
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

    unit = entity->ext.unit;
    def = unit->def;
    if (def == NULL) {
        return 0;
    }
    if ((def->flags & UNIT_DEF_ENGINE_FX) == 0) {
        return 0;
    }

    engine = def->engine;
    /* engine->unknown_04: the duration of the pitch ramp, in ticks (not named in s10.h yet) */
    duration = (s32)engine->unknown_04;
    elapsed = (s32)(g_gameTime - unit->bonus_start);
    if (elapsed >= duration) {
        *pitch = 1.0f;
    } else {
        *pitch = (f32)elapsed / (f32)duration;
    }
    return 1;
}
