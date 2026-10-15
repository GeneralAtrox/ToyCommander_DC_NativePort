#include "game.h"

/* Counts a new query on the spatial grid, then walks the grid cells along the query ray
 * (Grid_WalkRayCells calls visit for each cell). */
void Grid_WalkRay(GridQuery *q, GridCellFn visit, f32 unused_fr4, f32 pass_fr5)
{
    SpatialGrid *grid;

    (void)unused_fr4;
    (void)pass_fr5;
    grid = WORLD_GRID(g_world);
    grid->stamp++;
    Grid_WalkRayCells(&grid->min, &grid->cell_size, grid->dim_x, grid->dim_y,
                      q->origin.x, q->origin.y, q->origin.z,
                      q->dir.x, q->dir.y, q->dir.z,
                      grid->dim_z, visit, q, q->max_dist);
}
