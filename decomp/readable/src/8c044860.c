#include "game.h"

/* Starts a new grid query: bumps the world grid's stamp, so entities can tell which query last visited them. */
void Grid_NewQuery(void)
{
    SpatialGrid *grid = WORLD_GRID(g_world);

    grid->stamp = grid->stamp + 1u;
}
