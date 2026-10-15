#include "game.h"

/* Keeps a unit's engine sound playing and spawns its engine effect every engine->interval ticks. */
void Unit_UpdateEngineFx(Entity *unit)
{
    UnitExt *ext = unit->ext.unit;
    UnitDef *def = ext->def;
    UnitSlots *slots;
    UnitEngineState *state;
    const UnitEngineFx *engine;
    RigidBody *body;
    const SoundDef *sound_def;
    const EffectDef *effect_def;
    u32 now;

    if (def == NULL) {
        return;
    }
    if ((def->flags & UNIT_DEF_ENGINE_FX) == 0) {
        return;
    }

    slots = ext->slots_info;
    state = slots->engine;
    engine = def->engine;
    body = unit->body;

    if (engine->sound > 0 && state->sound == 0) {
        sound_def = World_GetSoundDef(engine->sound);
        state->sound = Sound_Play(sound_def, &body->xform.pos, SOUND_POS_UNIT, unit, 0.0f, 0);
    }

    if (engine->effect <= 0 || engine->interval <= 0) {
        return;
    }

    now = g_gameTime;
    if (state->next_fx_time == 0) {
        state->next_fx_time = now + (u32)engine->interval;
    } else {
        if (now < state->next_fx_time) {
            return;
        }
        state->next_fx_time += (u32)engine->interval;
    }

    effect_def = World_GetEffectDef(engine->effect);
    Effect_Spawn(effect_def, 0u, &body->xform, body, (u32)engine->point, 0u, EFFECT_POS_BODY_POINT);
}
