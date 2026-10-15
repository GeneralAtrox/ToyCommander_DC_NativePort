#include "game.h"

/* Sets the throttle of the unit with the given entity id (ENTITY_SELF = the current entity). The value is limited
 * to the unit's range (kind 11 runs 0..1, kinds 10 and 12 -1..1), stored as the track throttle, and ramped to. */
void Unit_SetThrottleById(s32 id, f32 throttle)
{
    Entity **table;
    Entity *entity;
    UnitExt *unit;
    s32 kind;
    f32 value;

    if (id == ENTITY_NONE) {
        return;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    table = g_world->entities;
    entity = table[id - 1];
    kind = entity->desc->kind;
    if (kind != ENTITY_KIND_UNIT_K10 && kind != ENTITY_KIND_UNIT_K11 && kind != ENTITY_KIND_UNIT_K12) {
        return;
    }

    unit = entity->ext.unit;

    value = throttle;
    if (value > RAMP_LIMIT) {
        value = RAMP_LIMIT;
    }
    if (kind == ENTITY_KIND_UNIT_K11) {
        if (0.0f > value) {
            value = 0.0f;
        }
    } else {
        if (-RAMP_LIMIT > value) {
            value = -RAMP_LIMIT;
        }
    }

    unit->track_throttle = value;
    Ramp_SetTarget(&unit->throttle, unit->track_ramp_ticks, value);
}
