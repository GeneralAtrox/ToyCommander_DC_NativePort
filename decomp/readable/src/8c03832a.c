#include "game.h"

/* Runs the per-frame callback of every mesh-list entity whose state has ENTITY_STATE_FRAME_FN set. The next entity
 * is taken from the kind data read before the callback, as the original does. */
void World_RunMeshListCallbacks(void)
{
    GameWorld *world;
    Entity *entity;
    EntityExtMesh *mesh_ext;
    EntityFrameFn frame_fn;

    world = g_world;
    if (WORLD_MESH_LIST_ON(world) == 0) {
        return;
    }

    entity = WORLD_MESH_LIST(world);
    while (entity != NULL) {
        mesh_ext = (EntityExtMesh *)entity->ext.base;
        if ((entity->state_flags & ENTITY_STATE_FRAME_FN) != 0) {
            frame_fn = ENTITY_FRAME_FN(entity);
            if (frame_fn != NULL) {
                frame_fn(entity);
            }
        }
        entity = mesh_ext->next;
    }
}
