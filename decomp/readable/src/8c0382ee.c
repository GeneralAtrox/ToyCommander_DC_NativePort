#include "game.h"

/* Runs the frame function of each entity on the world's hook list, in list order. */
void World_RunEntityHooks(void)
{
    GameWorld *world;
    Entity *entity;
    EntityExtBase *ext;
    EntityFrameFn frame;

    world = g_world;
    if (world->hook_count == 0) {
        return;
    }
    entity = world->hook_list;
    while (entity != NULL) {
        ext = entity->ext.base;
        frame = entity->frame_fn;
        if (frame != NULL) {
            frame(entity);
        }
        entity = ext->hook_next;
    }
}
