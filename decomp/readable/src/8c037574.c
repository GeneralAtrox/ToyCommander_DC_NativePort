#include "game.h"

/* Runs one physics step for each active entity on list A (kinds 7 and 8). */
void Physics_UpdateListA(void)
{
    GameWorld *world = g_world;
    Entity *entity;
    EntityExtA *ext;
    s32 kind;

    if (world->list_a_count == 0) {
        return;
    }

    entity = world->list_a;
    while (entity != NULL) {
        ext = entity->ext.a;
        if ((entity->state_flags & (ENTITY_STATE_HALTED | ENTITY_STATE_HALTED_A)) == 0u &&
            (entity->state_flags & ENTITY_STATE_ACTIVE) != 0u) {
            kind = entity->desc->kind;
            if (kind == 7 || kind == 8) {
                Physics_StepEntityA(entity);
            }
        }
        entity = ext->next;
    }
}
