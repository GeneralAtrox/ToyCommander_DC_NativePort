#include "game.h"

/* Updates the grid node of each entity on the world's grid list whose kind data has the grid flag set. */
void World_UpdateGridList(void)
{
    GameWorld *world = g_world;
    Entity *entity;
    EntityExtBase *ext;

    if (WORLD_GRID_LIST_ON(world) == 0u) {
        return;
    }
    entity = WORLD_GRID_LIST(world);
    while (entity != NULL) {
        ext = entity->ext.base;
        if (ENTITY_EXT_GRID_ON(ext) > 0) {
            GridNode_Insert(&entity->grid);
        }
        entity = ENTITY_EXT_GRID_NEXT(ext);
    }
}
