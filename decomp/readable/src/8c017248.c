#include "game.h"

/* Casts the query's ray against the entities in grid cell (x, y, z) and records the nearest hit in the query when
 * it is nearer than the hit so far. The query's ignore is a projectile: its owner is never hit. Returns 1 when the
 * recorded hit is not in that cell (or there is none), 0 when it is. */
s32 Projectile_TestCell(s32 x, s32 y, s32 z, GridQuery *query)
{
    Projectile *shot = (Projectile *)query->ignore;
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    u32 dim_x = (u32)grid->dim_x;
    u32 dim_y = (u32)grid->dim_y;
    u32 cell_index = (u32)x + dim_x * ((u32)y + dim_y * (u32)z);
    GridCell *cell = &grid->cells[cell_index];
    GridLink *link;
    Entity *hit_entity = NULL;
    f32 best_dist = query->hit_dist;
    Vec3 best_hit = { 0.0f, 0.0f, 0.0f };
    Vec3 hit = { 0.0f, 0.0f, 0.0f };
    s32 cell_pos[3] = { 0, 0, 0 };

    for (link = cell->head; link != NULL; link = link->next) {
        Entity *candidate;
        f32 dist;

        if (link->type != GRID_LINK_ENTITY) {
            continue;
        }
        candidate = link->entity;
        if (candidate == shot->owner || candidate->grid_stamp == grid->stamp) {
            continue;
        }
        if ((candidate->state_flags & ENTITY_STATE_HALTED) != 0 ||
            (candidate->state_flags & ENTITY_STATE_ACTIVE) == 0) {
            continue;
        }

        candidate->grid_stamp = grid->stamp;
        dist = RigidBody_CastRay(candidate->body, &hit, &query->origin, &query->dir);
        if (best_dist > dist) {
            best_dist = dist;
            best_hit = hit;
            hit_entity = candidate;
        }
    }

    if (hit_entity != NULL && query->hit_dist > best_dist) {
        query->hit = (u32)(uintptr_t)hit_entity;
        query->hit_dist = best_dist;
        query->hit_pos = best_hit;
    }

    if (query->hit == 0u) {
        return 1;
    }

    Grid_CellOfPoint(cell_pos, &query->hit_pos);
    if (cell_pos[0] != x || cell_pos[1] != y || cell_pos[2] != z) {
        return 1;
    }
    return 0;
}
