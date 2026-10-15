#include "game.h"

/* Returns the id of the nearest entity on the kind 8 list to entity id (ENTITY_SELF = the current entity) that is
 * not halted and is on another team, or ENTITY_NONE. Team -2 is skipped. */
s32 Entity_FindNearestEnemy(s32 id)
{
    GameWorld *world;
    Entity *self;
    Entity *candidate;
    const Vec3 *self_pos;
    Vec3 offset;
    f32 nearest_sq;
    f32 dist_sq;
    u32 candidate_team;
    s32 nearest_id;

    if (id == ENTITY_NONE) {
        return ENTITY_NONE;
    }
    if (id == ENTITY_SELF) {
        id = g_currentEntityId;
    }

    world = g_world;
    self = world->entities[id - 1];
    if (self->desc->kind < ENTITY_KIND_XFORM) {
        return ENTITY_NONE;
    }

    self_pos = &self->body->xform.pos;
    nearest_id = ENTITY_NONE;
    nearest_sq = 1000000000.0f;

    candidate = WORLD_LIST_K8(world)->head;
    while (candidate != NULL) {
        if ((candidate->state_flags & ENTITY_STATE_HALTED) == 0u) {
            candidate_team = candidate->ext.a->value_124;
            if (candidate_team != 0xfffffffeu && candidate_team != self->ext.a->value_124) {
                ScriptVec3_Sub(&offset, self_pos, &candidate->body->xform.pos);
                dist_sq = Vec3_LengthSq(&offset);
                if (nearest_sq > dist_sq) {
                    nearest_sq = dist_sq;
                    nearest_id = (s32)candidate->value_84;
                }
            }
        }
        candidate = ENTITY_EXT_NEXT_K8(candidate->ext.base);
    }

    return nearest_id;
}
