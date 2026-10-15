#include "game.h"

/* Returns 1 when the entity's body overlaps the body of an active entity in one of its grid cells that cannot be
 * damaged. Each entity in the cells is visited once per grid query (its grid_stamp records the query). */
u32 Entity_OverlapsUndamageable(Entity *e)
{
    GameWorld *world;
    SpatialGrid *grid;
    GridRange *range;
    RigidBody *body;
    RigidBody *other_body;
    Entity *other;
    GridLink *link;
    u32 stride;
    u32 cell_index;
    s32 x;
    s32 y;
    s32 z;

    body = e->body;
    if (body->model == NULL) {
        return 0;
    }

    world = g_world;
    grid = world->mem.grid;
    range = GRID_NODE_RANGE(&e->grid);
    if (e->grid.cells[0] == GRID_CELL_NONE) {
        return 0;
    }

    grid->stamp += 1u;
    stride = (u32)grid->dim_x * (u32)grid->dim_y;

    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                cell_index = (u32)x + (u32)y * (u32)grid->dim_x + (u32)z * stride;

                for (link = grid->cells[cell_index].head; link != NULL; link = link->next) {
                    if (link->type == GRID_LINK_ENTITY) {
                        other = link->entity;
                        if (other->grid_stamp != grid->stamp) {
                            other->grid_stamp = grid->stamp;
                            if (other != e &&
                                (other->state_flags & (ENTITY_STATE_HALTED | ENTITY_STATE_DAMAGEABLE)) == 0 &&
                                (other->state_flags & ENTITY_STATE_ACTIVE) != 0) {
                                other_body = other->body;
                                if (other_body->model != NULL) {
                                    if (RigidBody_Overlaps(body, other_body) != 0) {
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return 0;
}
