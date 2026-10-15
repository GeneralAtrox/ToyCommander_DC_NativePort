#include "game.h"

/* Runs the kind function of every entity on the world's hook list, if the list is not empty. */
void World_RunHookKindFns(void)
{
    GameWorld *world = g_world;
    Entity *entity;
    EntityFrameFn kind_fn;

    if (world->hook_count == 0) {
        return;
    }

    entity = world->hook_list;
    while (entity != NULL) {
        kind_fn = entity->kind_fn;
        if (kind_fn != NULL) {
            kind_fn(entity);
        }
        entity = entity->ext.base->hook_next;
    }
}
