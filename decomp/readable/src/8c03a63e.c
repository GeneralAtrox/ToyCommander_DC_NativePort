#include "game.h"

static f32 abs_f32(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

/* Starts, updates or turns off the thrust beams of a unit: one emitter per UnitDef beam, running between the two
 * body points the beam joins. The beams are off while the throttle is idle; a kind 12 unit stays on while its
 * body is moving along its up axis. */
void Unit_UpdateThrustBeams(Entity *unit)
{
    UnitExt *ext;
    UnitDef *def;
    UnitSlots *slots;
    RigidBody *body;
    FxEmitter **beam_slots;
    const UnitBeam *beams;
    Vec3 from;
    Vec3 to;
    f32 vertical_speed;
    s32 beam_off = 0;
    s32 beam_index;
    s32 team;
    s32 player_num;
    s32 count;
    s32 i;

    ext = unit->ext.unit;
    def = ext->def;
    if (def == NULL || def->beam_count == 0) {
        return;
    }
    slots = ext->slots_info;
    beam_slots = slots->beams;
    beams = def->beams;
    body = unit->body;

    if (unit->desc->kind == UNIT_KIND_K12) {
        if (ext->throttle.value < 0.0001f) {
            /* The body's y axis: the second column of its rotation. It is held in from, which the
             * beam points overwrite below. */
            from.x = body->xform.rot.row[0].y;
            from.y = body->xform.rot.row[1].y;
            from.z = body->xform.rot.row[2].y;
            vertical_speed = Vec3_Dot(&body->dyn.velocity, &from);
            if (abs_f32(vertical_speed) < 0.0001f) {
                beam_off = 1;
            }
        }
    } else if (ext->throttle.value < 0.0001f) {
        beam_off = 1;
    }

    /* Which effect of each beam is used: 0 for a player's unit, 1..4 for the others. */
    if (g_sceneIsGroup9 != 0) {
        team = ext->team;
        if (team < 0 || team > 3) {
            beam_index = 1;
        } else {
            beam_index = team + 1;
        }
    } else if ((unit->state_flags & ENTITY_STATE_PLAYER) != 0) {
        beam_index = 0;
    } else {
        player_num = ext->player_num;
        if (player_num <= 0 || player_num > 12) {
            return;
        }
        beam_index = Shc_DivS32(3, player_num - 1) + 1;
    }

    count = def->beam_count;
    for (i = 0; i < count; i++) {
        FxEmitter **emitter_slot;
        const EffectDef *effect;
        s32 effect_id;

        effect_id = beams[i].effects[beam_index];
        if (effect_id <= 0) {
            continue;
        }
        emitter_slot = &beam_slots[i];
        if (beam_off != 0) {
            *emitter_slot = NULL;
            continue;
        }

        RigidBody_GetPointPos(&from, body, beams[i].point_a);
        RigidBody_GetPointPos(&to, body, beams[i].point_b);
        if (*emitter_slot == NULL) {
            effect = World_GetEffectDef(effect_id);
            *emitter_slot = Effect_Spawn(effect, 0, &body->xform, &from, (u32)(uintptr_t)&to, 0, 0);
        } else {
            Beam_Update(*emitter_slot, &from, &to);
        }
    }
}
