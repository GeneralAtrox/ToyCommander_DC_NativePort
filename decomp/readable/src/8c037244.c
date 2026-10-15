#include "game.h"

/* Runs the controller of each unit on list B whose body is disabled, then collides those bodies. */
void Units_UpdateDisabledBodies(void)
{
    GameWorld *world;
    Entity *node;
    EntityExtB *ext;
    s32 kind;

    world = g_world;
    if (world->list_b_count == 0) {
        return;
    }

    node = world->list_b;
    while (node != NULL) {
        if ((node->state_flags & ENTITY_STATE_HALTED) == 0 &&
            (node->body->flags & RIGID_DISABLED) != 0) {
            kind = node->desc->kind;
            if (kind == 10) {
                Unit_ControlK10(node, 1);
            } else if (kind == 11) {
                Unit_ControlK11(node, 1);
            } else if (kind == 12) {
                Unit_ControlK12(node, 1);
            }
        }
        ext = node->ext.b;
        node = ext->next;
    }

    node = g_world->list_b;
    while (node != NULL) {
        ext = node->ext.b;
        if ((node->state_flags & ENTITY_STATE_HALTED) == 0 &&
            (node->state_flags & ENTITY_STATE_ACTIVE) != 0 &&
            (node->body->flags & RIGID_DISABLED) != 0) {
            g_world->mem.grid->stamp += 1;
            Entity_CollideBodies(node, 1);
        }
        node = ext->next;
    }
}
