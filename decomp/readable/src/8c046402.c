#include "game.h"

/* Sets the entity's flow from a flow zone (the flow depth is given). */
static void Entity_SetFlow(Entity *e, const Zone *zone, f32 depth)
{
    ZoneFlow *flow = &ENTITY_EXT_FLOW(e->ext.base);

    flow->dir = zone->data.flow.dir;
    flow->speed = zone->data.flow.speed;
    flow->depth = depth;
    e->state_flags |= ENTITY_STATE_IN_FLOW;
}

/* Applies one zone the entity is inside. Returns the id of the gravity zone applied this frame (0 = none). */
static s32 Entity_ApplyZone(Entity *e, const Zone *zone, s32 is_physics, s32 applied_zone_id)
{
    EntityExtBase *ext = e->ext.base;
    RigidBody *body = e->body;
    const EffectDef *def;
    Vec3 probe;
    f32 depth;

    switch (zone->kind) {
    case ZONE_KIND_GRAVITY_PUSH:
        if (is_physics != 0) {
            if (applied_zone_id == 0 && ext->gravity_zone != zone->id) {
                if (ext->gravity_zone == 0) {
                    ENTITY_EXT_SAVED_ACCEL(ext) = ENTITY_EXT_ACCEL(ext);
                }
                ext->gravity_zone = zone->id;
                ENTITY_EXT_ACCEL(ext) = zone->data.accel;
            }
            applied_zone_id = zone->id;
        }
        break;

    case ZONE_KIND_GRAVITY_SET:
        if (is_physics != 0 && applied_zone_id == 0) {
            ENTITY_EXT_ACCEL(ext) = zone->data.accel;
        }
        break;

    case ZONE_KIND_FLOW_DEPTH:
        depth = Zone_GetFlowDepth(&body->xform.pos, zone);
        if (depth > 0.0f) {
            Entity_SetFlow(e, zone, depth);
        }
        break;

    case ZONE_KIND_TELEPORT:
        Mem_Copy(&body->xform, &zone->data.teleport, (u32)sizeof(Transform));
        Entity_PlaySoundAt(e, SOUND_TELEPORT, &body->xform.pos);
        def = World_GetEffectDef(EFFECT_TELEPORT);
        Effect_Spawn(def, 0u, &body->xform, NULL, 0u, 0u, NULL);
        if ((e->state_flags & ENTITY_STATE_HALTED_A) != 0) {
            Unit_ClearBeams(e);
        }
        break;

    case ZONE_KIND_FLOW:
        Entity_SetFlow(e, zone, 1.0f);
        break;

    case ZONE_KIND_FLOW_FLAT:
        probe.x = zone->data.flow.center.x;
        probe.y = body->xform.pos.y;
        probe.z = zone->data.flow.center.z;
        depth = Zone_GetFlowDepth(&probe, zone);
        if (depth > 0.0f) {
            Entity_SetFlow(e, zone, depth);
        }
        break;

    default:
        break;
    }
    return applied_zone_id;
}

/* Applies the zones linked into one grid cell. */
static s32 Entity_ApplyCellZones(Entity *e, const SpatialGrid *grid, const GridCell *cell, s32 is_physics,
                                 s32 applied_zone_id)
{
    GridLink *link;
    GridObject *obj;
    const Zone *zone;

    for (link = cell->occluders; link != NULL; link = link->next) {
        if (link->type != GRID_LINK_ZONE) {
            continue;
        }
        obj = (GridObject *)link->entity;
        /* unknown_00 holds the query stamp: a zone is visited once per query */
        if (obj->unknown_00 == grid->stamp) {
            continue;
        }
        obj->unknown_00 = grid->stamp;
        zone = obj->zone;
        if (zone->kind < ZONE_KIND_FIRST_ACTIVE) {
            continue;
        }
        if (Zone_ContainsPoint(&e->body->xform.pos, zone) == 0) {
            continue;
        }
        applied_zone_id = Entity_ApplyZone(e, zone, is_physics, applied_zone_id);
    }
    return applied_zone_id;
}

/* Applies the zones the entity's body is inside (gravity, flow, teleport). Gravity pushed by a zone is undone
 * once the entity has left every push zone. */
void Entity_UpdateZones(Entity *e)
{
    GameWorld *world;
    SpatialGrid *grid;
    GridRange *range;
    EntityExtBase *ext;
    s32 kind;
    s32 is_physics;
    s32 applied_zone_id;
    s32 x;
    s32 y;
    s32 z;

    if ((e->state_flags & ENTITY_STATE_NO_GRID) != 0) {
        return;
    }
    e->state_flags &= ~ENTITY_STATE_IN_FLOW;
    range = GRID_NODE_RANGE(&e->grid);
    if (range->min_x == GRID_CELL_NONE) {
        return;
    }
    if (e->body->model == NULL) {
        return;
    }

    world = g_world;
    grid = world->mem.grid;
    grid->stamp++;

    kind = e->desc->kind;
    is_physics = (kind >= ENTITY_KIND_PHYSICS && kind <= ENTITY_KIND_UNIT_K10);

    applied_zone_id = 0;
    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                s32 index = x + (y + z * grid->dim_y) * grid->dim_x;

                applied_zone_id = Entity_ApplyCellZones(e, grid, &grid->cells[index], is_physics,
                                                        applied_zone_id);
            }
        }
    }

    if (is_physics == 0) {
        return;
    }
    if (applied_zone_id != 0) {
        return;
    }
    ext = e->ext.base;
    if (ext->gravity_zone <= 0) {
        return;
    }
    ext->gravity_zone = 0;
    ENTITY_EXT_ACCEL(ext) = ENTITY_EXT_SAVED_ACCEL(ext);
}
