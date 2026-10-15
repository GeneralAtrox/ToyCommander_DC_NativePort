#include "game.h"

/* The id of the nearest kind-8 target of the given team, measured from entity id's body; 0 if there is none.
 * Halted entities and team -2 are skipped. */
s32 Entity_FindNearestTargetOfTeam(s32 id, s32 team)
{
    GameWorld *world;
    Entity *entity;
    const EntityDesc *desc;
    Vec3 *origin;
    Entity *node;
    UnitExt *unit;
    Vec3 diff;
    f32 nearest_sq;
    f32 dist_sq;
    s32 entity_id;
    s32 found;

    if (id == ENTITY_NONE) {
        return ENTITY_NONE;
    }
    entity_id = id;
    if (entity_id == ENTITY_SELF) {
        entity_id = g_currentEntityId;
    }

    world = g_world;
    entity = world->entities[entity_id - 1];
    desc = entity->desc;
    if (desc->kind < ENTITY_KIND_XFORM) {
        return ENTITY_NONE;
    }

    origin = &entity->body->xform.pos;
    nearest_sq = 1000000000.0f;
    found = ENTITY_NONE;
    node = WORLD_LIST_K8(world)->head;
    while (node != NULL) {
        unit = ENTITY_UNIT(node);
        if ((node->state_flags & ENTITY_STATE_HALTED) == 0) {
            if (unit->team != -2 && unit->team == team) {
                ScriptVec3_Sub(&diff, origin, &node->body->xform.pos);
                dist_sq = Vec3_LengthSq(&diff);
                if (nearest_sq > dist_sq) {
                    nearest_sq = dist_sq;
                    found = (s32)node->value_84;
                }
            }
        }
        node = ENTITY_EXT_NEXT_K8(unit);
    }
    return found;
}
