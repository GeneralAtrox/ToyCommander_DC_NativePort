#include "game.h"

/* Gives the pickup to the first driven unit whose body overlaps it. The units in the grid cells the pickup
 * covers are tried in order; a unit visited already in this query is skipped. A taken pickup gets its respawn
 * deadline (-1 when it has no respawn timer). */
u32 Pickup_CheckTaken(Entity *pickup)
{
    RigidBody *body = pickup->body;
    EntityExtBase *ext = pickup->ext.base;
    GameWorld *world;
    SpatialGrid *grid;
    GridRange *range;
    s32 slice;
    s32 x;
    s32 y;
    s32 z;
    GridLink *link;
    Entity *taker;
    u32 flags;
    u32 respawn_ticks;

    if (body->model == NULL) {
        return 0;
    }

    world = g_world;
    grid = world->mem.grid;
    range = GRID_NODE_RANGE(&pickup->grid);
    if (range->min_x == GRID_CELL_NONE) {
        return 0;
    }

    grid->stamp++;
    slice = grid->dim_x * grid->dim_y;

    for (z = range->min_z; z < range->max_z; z++) {
        for (y = range->min_y; y < range->max_y; y++) {
            for (x = range->min_x; x < range->max_x; x++) {
                for (link = grid->cells[x + y * grid->dim_x + z * slice].head; link != NULL; link = link->next) {
                    if (link->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    taker = link->entity;
                    if (taker->grid_stamp == grid->stamp) {
                        continue;
                    }
                    taker->grid_stamp = grid->stamp;

                    flags = taker->state_flags;
                    if ((flags & ENTITY_STATE_HALTED) != 0) {
                        continue;
                    }
                    /* 0x80 is ENTITY_STATE_STEERED (s04.h): only a driven unit takes a pickup */
                    if ((flags & 0x80u) == 0) {
                        continue;
                    }
                    if ((flags & ENTITY_STATE_ACTIVE) == 0) {
                        continue;
                    }
                    if (taker->body->model == NULL) {
                        continue;
                    }
                    if (RigidBody_Overlaps(body, taker->body) == 0) {
                        continue;
                    }
                    if (Pickup_Apply(*(s32 *)((u8 *)ext + 0xc4), *(s32 *)((u8 *)ext + 0xc8), taker) == 0) {
                        continue;
                    }

                    respawn_ticks = *(u32 *)((u8 *)ext + 0xcc);
                    if (respawn_ticks == 0) {
                        *(u32 *)((u8 *)ext + 0xd0) = 0xffffffffu;
                    } else {
                        *(u32 *)((u8 *)ext + 0xd0) = g_gameTime + respawn_ticks;
                    }
                    return 1;
                }
            }
        }
    }

    return 0;
}
