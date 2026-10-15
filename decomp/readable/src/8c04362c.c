#include "game.h"

/* Takes the next free link from the grid's link pool. The pool cursor moves past the taken link and wraps to the
 * start of the pool at its end; a link is free when its type is 0. */
GridLink *Grid_AllocLink(void)
{
    SpatialGrid *grid = WORLD_GRID(g_world);
    GridLink *link = GRID_LINK_POOL_CURSOR(grid);

    for (;;) {
        if (link >= GRID_LINK_POOL_END(grid)) {
            link = GRID_LINK_POOL(grid);
        }
        if (link->type == 0) {
            break;
        }
        link++;
    }

    GRID_LINK_POOL_CURSOR(grid) = link + 1;
    return link;
}
