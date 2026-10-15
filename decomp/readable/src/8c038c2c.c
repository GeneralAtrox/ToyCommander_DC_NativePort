#include "game.h"

/* Appends an occluder to g_activeOccluders. */
static void Occluders_AddActive(Occluder *occ)
{
    s32 count = g_activeOccluderCount;

    g_activeOccluderCount = count + 1;
    g_activeOccluders[count] = occ;
}

/* True when the cell lies inside the grid. */
static s32 Occluders_CellInGrid(const SpatialGrid *grid, const s32 *cell)
{
    return cell[0] >= 0 && cell[0] < grid->dim_x
        && cell[1] >= 0 && cell[1] < grid->dim_y
        && cell[2] >= 0 && cell[2] < grid->dim_z;
}

/* Collects the occluders that may hide the scene from the camera: the ones listed in the camera's grid cell, or
 * all of them when the camera is outside the grid. Each one in the frustum is updated and added to
 * g_activeOccluders. */
void Occluders_CollectVisible(void)
{
    SpatialGrid *grid;
    GridDesc *desc;
    GridLink *link;
    Occluder *occluders;
    Occluder *occ;
    s32 cell[3] = {0, 0, 0};
    s32 occluder_count;
    s32 i;
    u32 index;

    g_activeOccluderCount = 0;
    grid = g_world->mem.grid;
    desc = g_world->mem.occluder_block;
    if (desc->occluder_count == 0) {
        return;
    }

    Grid_CellOfPoint(cell, &g_cameraTransform.pos);
    if (Occluders_CellInGrid(g_world->mem.grid, cell)) {
        index = ((u32)cell[2] * (u32)grid->dim_y + (u32)cell[1]) * (u32)grid->dim_x + (u32)cell[0];
        link = grid->cells[index].occluders;
        while (link != NULL) {
            /* GridLink.type 8 is an occluder link; its entity word holds the Occluder. */
            if (link->type == 8) {
                occ = (Occluder *)link->entity;
                if (Occluder_InFrustum(occ) != 0) {
                    Occluders_AddActive(occ);
                    Occluder_Update(occ);
                }
            }
            link = link->next;
        }
    } else {
        occluders = g_world->mem.occluders;
        occluder_count = g_world->mem.occluder_block->occluder_count;
        for (i = 0; i < occluder_count; i++) {
            occ = occluders + i;
            if (Occluder_InFrustum(occ) != 0) {
                Occluder_Update(occ);
                Occluders_AddActive(occ);
            }
        }
    }
}
