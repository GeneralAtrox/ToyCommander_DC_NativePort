#include "game.h"

/* Attenuates a ray passing through grid cell (x, y, z): each zone of kind 3 in the cell that the ray hits
 * multiplies the ray's remaining strength (query->hit_pos.x) by the zone's factor (its data word at 0x18).
 * Returns 0 when the strength drops to zero or below, 1 otherwise. */
s32 Zone_AttenuateRayCell(s32 x, s32 y, s32 z, GridQuery *query)
{
    SpatialGrid *grid = WORLD_GRID(g_world);
    u32 cell_index = (u32)z * grid->dim_y * grid->dim_x + (u32)y * grid->dim_x + (u32)x;
    RigidBody cell_body;
    Vec3 hit;
    GridLink *link;

    Mat3_SetScale(&cell_body.xform.rot, 1.0f);

    link = grid->cells[cell_index].occluders;
    while (link != NULL) {
        if (link->type == GRID_LINK_ZONE) {
            GridObject *object = (GridObject *)link->entity;

            if (object->unknown_00 != grid->stamp) {
                Zone *zone;

                object->unknown_00 = grid->stamp;
                zone = ZONE_OF(object);
                if (zone->kind == 3) {
                    f32 strength;

                    cell_body.xform.pos = zone->origin;
                    RigidBody_CastRayShapes(&cell_body, ZONE_SHAPES(zone), zone->shape_count, &hit,
                                            query->origin.x, query->origin.y, query->origin.z, &query->dir);
                    strength = query->hit_pos.x * zone->data.accel.dir.x;
                    query->hit_pos.x = strength;
                    if (!(strength > 0.0f)) {
                        return 0;
                    }
                }
            }
        }
        link = link->next;
    }

    return 1;
}
