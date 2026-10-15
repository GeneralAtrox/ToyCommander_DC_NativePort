#include "game.h"

/* Sets up a ray from `from` towards `to` (unit direction, length in max_dist and hit_dist) and walks the
 * grid cells along it, calling GridCell_RayHitBodies for each one. */
void Grid_RayQuery(GridQuery *q, Entity *ignore, const Vec3 *from, const Vec3 *to, f32 unused_fr4, f32 pass_fr5)
{
    SpatialGrid *grid = g_world->mem.grid;
    f32 len_sq;
    f32 inv_len;
    f32 len;

    (void)unused_fr4;
    (void)pass_fr5;

    grid->stamp += 1u;

    Vec3_Sub(&q->dir, to, from);
    len_sq = Vec3_LengthSq(&q->dir);
    inv_len = sh4_fsrra(len_sq);
    Vec3_MulScalar(&q->dir, &q->dir, inv_len);

    q->ignore = ignore;
    q->origin = *from;

    len = len_sq * inv_len;
    q->max_dist = len;
    q->hit_dist = len;
    q->hit = 0u;

    grid->stamp += 1u;

    Grid_WalkRayCells(&grid->min, &grid->cell_size, grid->dim_x, grid->dim_y,
                      q->origin.x, q->origin.y, q->origin.z,
                      q->dir.x, q->dir.y, q->dir.z, grid->dim_z,
                      GridCell_RayHitBodies, q, q->max_dist);
}
