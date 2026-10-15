#include "game.h"

/* Updates each unit on list B that is not halted and whose body is not disabled, by its kind (10, 11 or 12). */
void Units_UpdateListB(s32 clear_hits, f32 step)
{
    GameWorld *world = g_world;
    Entity *node;
    s32 kind;

    if (world->list_b_count == 0) {
        return;
    }

    node = world->list_b;
    while (node != NULL) {
        if ((node->state_flags & ENTITY_STATE_HALTED) == 0u &&
            (node->body->flags & RIGID_DISABLED) == 0u) {
            kind = node->desc->kind;
            if (kind == ENTITY_KIND_UNIT_K10) {
                sh4_set_r(14, sh4_r(14));
                Unit_UpdateKind10(node, clear_hits, step);
            } else if (kind == ENTITY_KIND_UNIT_K11) {
                sh4_set_r(14, sh4_r(14));
                Unit_UpdateKind11(node, clear_hits, step);
            } else if (kind == ENTITY_KIND_UNIT_K12) {
                sh4_set_r(14, sh4_r(14));
                Unit_UpdateKind12(node, clear_hits, step);
            }
        }
        node = node->ext.b->next;
    }
}
