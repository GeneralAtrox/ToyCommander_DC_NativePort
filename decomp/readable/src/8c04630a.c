#include "game.h"

/* Sets the fog for the viewport's camera position: the first fog zone that contains it selects the fog,
 * otherwise the default fog is applied. Does nothing while the viewport follows no entity or the camera is
 * outside the grid. */
void Viewport_UpdateFogZone(Viewport *vp)
{
    GameWorld *world;
    SpatialGrid *grid;
    GridCell *cells;
    s32 cell[3] = { 0, 0, 0 };
    s32 index;
    GridLink *link;
    GridObject *object;
    Zone *zone;
    s32 fog_selected = 0;

    if (vp->followed == NULL) {
        return;
    }

    Grid_CellOfPoint(cell, &vp->cam_xf.pos);

    world = g_world;
    grid = world->mem.grid;
    if (cell[0] < 0 || cell[1] < 0 || cell[2] < 0 ||
        cell[0] >= grid->dim_x || cell[1] >= grid->dim_y || cell[2] >= grid->dim_z) {
        return;
    }

    cells = grid->cells;
    index = cell[0] + cell[1] * grid->dim_x + cell[2] * grid->dim_x * grid->dim_y;

    /* The zone links of a cell hang off its second list (GridCell word 0x04). */
    link = cells[index].occluders;
    while (link != NULL) {
        if (link->type == GRID_LINK_ZONE) {
            object = (GridObject *)link->entity;
            zone = object->zone;
            if (zone->kind == ZONE_KIND_FOG &&
                Zone_ContainsPoint(&vp->cam_xf.pos, zone) != 0) {
                fog_selected = Fog_Select(zone->data.fog.index, &zone->data.fog.color);
            }
        }
        link = link->next;
    }

    if (fog_selected == 0) {
        Fog_ApplyDefault();
    }
}
