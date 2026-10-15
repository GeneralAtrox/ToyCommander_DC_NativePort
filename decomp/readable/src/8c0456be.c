#include "game.h"

/* Applies the pickup to an entity the object touches. The pickup takes effect: the object is freed. */
static u32 PickupTouchesEntity(WorldObject *obj, Entity *entity)
{
    u32 state;
    RigidBody *body;

    state = entity->state_flags;
    if ((state & ENTITY_STATE_HALTED) != 0) {
        return 0;
    }
    if ((state & ENTITY_STATE_HALTED_A) == 0) {
        return 0;
    }
    if ((state & ENTITY_STATE_ACTIVE) == 0) {
        return 0;
    }

    body = entity->body;
    if (body->model == NULL) {
        return 0;
    }
    if (RigidBody_Overlaps((const RigidBody *)WORLD_OBJECT_NODE(obj), body) == 0) {
        return 0;
    }
    if (Pickup_Apply(obj->count, (s32)obj->value_c8, entity) == 0) {
        return 0;
    }

    World_FreeObject(obj);
    return 1;
}

/* Walks the grid cells the object's bounds cover and gives the pickup to the first entity it touches.
 * Returns 1 when a pickup was taken, 0 otherwise. */
u32 WorldObject_CheckPickup(WorldObject *obj)
{
    GridRange *range;
    SpatialGrid *grid;
    u32 dim_x;
    u32 cells_per_slice;
    u32 cell_index;
    GridLink *link;
    s32 cell_x;
    s32 cell_y;
    s32 cell_z;

    if (WORLD_OBJECT_NODE(obj)->mesh == NULL) {
        return 0;
    }
    if (obj->grid.cells[0] == GRID_CELL_NONE) {
        return 0;
    }

    range = GRID_NODE_RANGE(&obj->grid);
    grid = g_world->mem.grid;
    grid->stamp += 1;
    dim_x = (u32)grid->dim_x;
    cells_per_slice = dim_x * (u32)grid->dim_y;

    for (cell_z = range->min_z; cell_z < range->max_z; cell_z++) {
        for (cell_y = range->min_y; cell_y < range->max_y; cell_y++) {
            for (cell_x = range->min_x; cell_x < range->max_x; cell_x++) {
                cell_index = (u32)cell_z * cells_per_slice + (u32)cell_y * dim_x + (u32)cell_x;
                for (link = grid->cells[cell_index].head; link != NULL; link = link->next) {
                    if (link->type != GRID_LINK_ENTITY) {
                        continue;
                    }
                    if (link->entity->grid_stamp == grid->stamp) {
                        continue;
                    }
                    link->entity->grid_stamp = grid->stamp;
                    if (PickupTouchesEntity(obj, link->entity) != 0) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
