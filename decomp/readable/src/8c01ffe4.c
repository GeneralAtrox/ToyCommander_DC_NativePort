#include "game.h"

/* Returns the value_84 word of the nearest non-halted unit of the given team to entity id, or 0 when there is
 * none. Distances are compared squared. */
s32 Unit_FindNearestOfTeam(s32 id, s32 team)
{
    Entity *self = g_world->entities[id - 1];
    Vec3 *self_pos;
    Entity *node;
    Vec3 diff;
    f32 best_sq;
    f32 dist_sq;
    s32 result = 0;

    if (self->desc->kind < ENTITY_KIND_XFORM) {
        return 0;
    }
    self_pos = &self->body->xform.pos;
    best_sq = 1000000000.0f;
    for (node = g_world->list_b; node != NULL; node = node->ext.b->next) {
        if ((node->state_flags & ENTITY_STATE_HALTED) == 0 && ENTITY_UNIT(node)->team == team) {
            ScriptVec3_Sub(&diff, self_pos, &node->body->xform.pos);
            dist_sq = Vec3_LengthSq(&diff);
            if (best_sq > dist_sq) {
                best_sq = dist_sq;
                result = (s32)node->value_84;
            }
        }
    }
    return result;
}
