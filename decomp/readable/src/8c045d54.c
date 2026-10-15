#include "game.h"

/* Adds every light linked into the cells of the node's grid range to the light list. Each light is added once
 * per call: the query stamp is kept in its entity. */
void Lights_AddInGridRange(const GridNode *node)
{
    SpatialGrid *grid = g_world->mem.grid;
    const GridRange *range = GRID_NODE_RANGE(node);
    u32 dim_x = (u32)grid->dim_x;
    u32 layer_stride = dim_x * (u32)grid->dim_y;
    u32 stamp;
    s32 x;
    s32 y;
    s32 z;

    grid->unknown_04 += 1u;
    stamp = grid->unknown_04;

    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                u32 cell_index = (u32)x + (u32)y * dim_x + (u32)z * layer_stride;
                GridLink *link = grid->cells[cell_index].lights;

                while (link != NULL) {
                    if (link->type == GRID_NODE_LIGHT) {
                        Entity *entity = link->entity;

                        if (entity->unknown_70 != stamp) {
                            Light *light = (Light *)entity->body;

                            entity->unknown_70 = stamp;
                            if ((light->flags & LIGHT_ON) != 0u) {
                                Light_AddToList(light);
                            }
                        }
                    }
                    link = link->next;
                }
            }
        }
    }
}
