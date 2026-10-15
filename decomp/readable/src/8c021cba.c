#include "game.h"

/* Casts the ray q against the active entities listed in grid cell (x, y, z) and keeps the nearest hit in q.
 * Returns 0 when the nearest hit point lies in cell (x, y, z), 1 when it lies elsewhere or there is no hit. */
s32 GridCell_RayHitActive(s32 x, s32 y, s32 z, GridQuery *q)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    u32 cell_index;
    u32 cell_addr;
    GridCell *grid_cell;
    GridLink *link;
    Entity *best = NULL;
    f32 best_dist = q->hit_dist;
    Vec3 best_hit = q->hit_pos;
    /* Kept across entities, as the callee's output slot is: it is only written on a hit. */
    Vec3 hit = { 0.0f, 0.0f, 0.0f };
    s32 hit_cell[3];

    cell_index = (u32)x + (u32)grid->dim_x * (u32)z * (u32)grid->dim_y + (u32)y * (u32)grid->dim_x;
    /* The cell address is 32-bit, as on the SH-4: a negative coordinate wraps and reaches a cell before the array. */
    cell_addr = (u32)(uintptr_t)grid->cells + cell_index * 12u;
    grid_cell = (GridCell *)(uintptr_t)cell_addr;

    for (link = grid_cell->head; link != NULL; link = link->next) {
        Entity *entity;
        f32 dist;

        if (link->type != GRID_LINK_ENTITY) {
            continue;
        }
        entity = link->entity;
        if (entity->grid_stamp == grid->stamp) {
            continue;
        }
        entity->grid_stamp = grid->stamp;
        if (entity == q->ignore) {
            continue;
        }
        if ((entity->state_flags & ENTITY_STATE_HALTED) != 0 || (entity->state_flags & ENTITY_STATE_ACTIVE) == 0) {
            continue;
        }

        dist = RigidBody_CastRay(entity->body, &hit, &q->origin, &q->dir);
        if (best_dist > dist) {
            best_dist = dist;
            best_hit = hit;
            best = entity;
        }
    }

    if (best != NULL) {
        if (q->hit_dist > best_dist) {
            q->hit_pos = best_hit;
            q->hit_dist = best_dist;
            q->hit = (u32)(uintptr_t)best;
        }
    }

    if (q->hit == 0) {
        return 1;
    }

    Grid_CellOfPoint(hit_cell, &q->hit_pos);
    if (hit_cell[0] == x && hit_cell[1] == y && hit_cell[2] == z) {
        return 0;
    }
    return 1;
}
