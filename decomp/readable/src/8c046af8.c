#include "game.h"

/* Inserts the grid node of each grid object of the current world into the spatial grid. */
void World_UpdateGridObjects(void)
{
    GameWorld *world = g_world;
    GridObject *obj = WORLD_GRID_OBJECTS(world);
    s32 remaining = WORLD_GRID_OBJECT_COUNT(world);

    while (remaining > 0) {
        GridNode_Insert(&obj->grid);
        remaining--;
        /* GridObject is 0x64 bytes */
        obj = (GridObject *)((u8 *)obj + 0x64);
    }
}
