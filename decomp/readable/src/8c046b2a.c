#include "game.h"

/* Casts the ray q against the bodies of the entities in grid cell (x, y, z) and keeps the nearest hit in q.
 * Each entity is tested once per query (grid_stamp). Returns 0 when the nearest hit lies in cell (x, y, z). */
s32 GridCell_RayHitBodies(s32 x, s32 y, s32 z, GridQuery *q)
{
    SpatialGrid *grid = g_world->mem.grid;
    s32 cell_index = x + grid->dim_x * grid->dim_y * z + grid->dim_x * y;
    GridLink *link = grid->cells[cell_index].head;
    Entity *best_entity = NULL;
    Vec3 best_pos = {0};
    Vec3 hit_pos = {0};
    f32 best_dist = q->hit_dist;
    s32 hit_cell[3] = {0};

    while (link != NULL) {
        if (link->type == GRID_LINK_ENTITY) {
            Entity *entity = link->entity;

            if (entity->grid_stamp != grid->stamp) {
                entity->grid_stamp = grid->stamp;
                if (entity != q->ignore) {
                    u32 flags = entity->state_flags;

                    if ((flags & ENTITY_STATE_HALTED) == 0 && (flags & ENTITY_STATE_ACTIVE) != 0) {
                        f32 dist = RigidBody_CastRay(entity->body, &hit_pos, &q->origin, &q->dir);

                        if (best_dist > dist) {
                            best_entity = entity;
                            best_dist = dist;
                            best_pos = hit_pos;
                        }
                    }
                }
            }
        }
        link = link->next;
    }

    if (best_entity != NULL && q->hit_dist > best_dist) {
        q->hit_pos = best_pos;
        q->hit_dist = best_dist;
        q->hit = (u32)(uintptr_t)best_entity;
    }

    if (q->hit != 0) {
        Grid_CellOfPoint(hit_cell, &q->hit_pos);
        if (hit_cell[0] == x && hit_cell[1] == y && hit_cell[2] == z) {
            return 0;
        }
    }
    return 1;
}
