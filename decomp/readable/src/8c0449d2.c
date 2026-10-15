#include "game.h"

/* Draws the objects linked into grid cell (x, y, z). An object is drawn once per grid stamp: its stamp word is
 * set to the grid's stamp when it is drawn. */
void Grid_DrawCell(s32 x, s32 y, s32 z)
{
    GameWorld *world = g_world;
    SpatialGrid *grid = world->mem.grid;
    u32 cells_x = (u32)grid->dim_x;
    u32 cells_y = (u32)grid->dim_y;
    u32 row_offset = (u32)y * cells_x;
    u32 layer = (u32)z;
    u32 cell_index = (u32)x + row_offset + layer * cells_y * cells_x;
    GridLink *link = grid->cells[cell_index].head;

    while (link != NULL) {
        if (link->type == GRID_LINK_ENTITY || link->type == 3) {
            Entity *entity = link->entity;

            if (entity->grid_stamp != grid->stamp) {
                entity->grid_stamp = grid->stamp;
                if (entity->frame_fn != NULL && (entity->state_flags & ENTITY_STATE_HALTED) == 0) {
                    ((void (*)(Entity *, u32, u32, u32))entity->frame_fn)(entity, row_offset, layer, cells_x);
                }
            }
        } else if (link->type == GRID_LINK_PROJECTILE) {
            Projectile *proj = (Projectile *)link->entity;

            /* The stamp word of a projectile is not named yet: it sits just before its grid node. */
            if (proj->unknown_0f4 != grid->stamp) {
                proj->unknown_0f4 = grid->stamp;
                Projectile_Draw(proj);
            }
        } else if (link->type == WORLD_OBJECT_GRID_TYPE) {
            WorldObject *object = (WorldObject *)link->entity;

            if (object->unknown_000 != grid->stamp) {
                object->unknown_000 = grid->stamp;
                WorldObject_Draw(object);
            }
        }
        link = link->next;
    }
}
