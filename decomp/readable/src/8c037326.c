#include "game.h"

/* Wakes the grid nodes of the entities on the grid list whose state changed. The view transform's rotation is
 * set to unit scale for the calls and the view transform is restored afterwards. */
void World_WakeChangedEntities(void)
{
    GameWorld *world = g_world;
    Transform savedView;
    SpatialGrid *grid;
    Entity *entity;
    EntityExtBase *ext;
    u32 flags;

    if (world->grid_list_on == 0u) {
        return;
    }

    savedView = g_viewTransform;
    Mat3_SetScale(&g_viewTransform.rot, 1.0f);

    world = g_world;
    grid = world->mem.grid;
    grid->stamp += 1u;

    entity = world->grid_list;
    while (entity != NULL) {
        ext = entity->ext.base;
        flags = entity->state_flags;
        if ((flags & ENTITY_STATE_CHANGED) != 0u) {
            entity->state_flags = flags & ~ENTITY_STATE_CHANGED;
            GridNode_WakeEntities(&entity->grid);
        }
        entity = ENTITY_EXT_GRID_NEXT(ext);
    }

    g_viewTransform = savedView;
}
