#include "game.h"

/* fabs of one single-precision value. */
static f32 fabs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* True when both steering inputs in the unit's controller are small (below 0.7 in size). */
static s32 Controller_SteerBothSmall(const u8 *controller)
{
    f32 steer_a = *(const f32 *)(controller + 0x146cu);
    f32 steer_b = *(const f32 *)(controller + 0x1470u);

    return (0.7f > fabs_f32(steer_a)) && (0.7f > fabs_f32(steer_b));
}

/* Updates the beams of a unit: each beam with an effect at the unit's level has its emitter
 * placed between its two body points, or is switched off. */
void Unit_UpdateBeams(Entity *unit)
{
    UnitExt *ext = unit->ext.unit;
    UnitDef *def = ext->def;
    RigidBody *body;
    UnitSlots *slots;
    const u8 *controller;
    const UnitBeam *beam_defs;
    FxEmitter **beam_slots;
    u32 set_index;
    u32 beam_mask;
    s32 beam_count;
    u32 bit;
    s32 i;

    if (def == NULL) {
        return;
    }
    if (def->beam_count == 0) {
        return;
    }
    if ((unit->state_flags & ENTITY_STATE_BEAMS) == 0u) {
        return;
    }

    body = unit->body;
    controller = body->control;
    slots = ext->slots_info;
    beam_defs = def->beams;
    beam_slots = slots->beams;

    /* Which of each beam's effect ids applies: the team's colour, or 0 for a player's unit. */
    if (g_sceneIsGroup9 != 0u) {
        s32 team = ext->team;

        if (team >= 0 && team <= 3) {
            set_index = (u32)team + 1u;
        } else {
            set_index = 1u;
        }
    } else if ((unit->state_flags & ENTITY_STATE_PLAYER) != 0u) {
        set_index = 0u;
    } else {
        s32 player_num = ext->player_num;

        if (player_num <= 0 || player_num > 12) {
            return;
        }
        set_index = (u32)Shc_DivS32((u32)(player_num - 1), (u32)(uintptr_t)ext) + 1u;
    }

    beam_mask = ext->beam_mask;
    beam_count = def->beam_count;
    bit = (beam_count > 2) ? 1u : 4u;

    for (i = 0; i < beam_count; i++) {
        const UnitBeam *beam_def = &beam_defs[i];
        FxEmitter **slot = &beam_slots[i];
        s32 effect_id = beam_def->effects[set_index];

        if (effect_id > 0) {
            if ((beam_mask & bit) == 0u || Controller_SteerBothSmall(controller)) {
                *slot = NULL;
            } else {
                Vec3 from;
                Vec3 to;

                RigidBody_GetPointPos(&from, body, beam_def->point_a);
                RigidBody_GetPointPos(&to, body, beam_def->point_b);
                if (*slot != NULL) {
                    Beam_Update(*slot, &from, &to);
                } else {
                    const EffectDef *effect = World_GetEffectDef(effect_id);

                    *slot = Effect_Spawn(effect, 0u, &body->xform, &from, (u32)(uintptr_t)&to, 0u, NULL);
                }
            }
        }
        bit <<= 1;
    }
}
