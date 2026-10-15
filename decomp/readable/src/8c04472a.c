#include "game.h"

/* Refreshes a grid node after its transform moved. If the position is unchanged and the mat3 is equal
 * the node stays put; if the node is still in the same cells it is removed from the grid; otherwise the
 * cached transform is refreshed and the node is re-inserted into its new cells. */
s32 GridNode_Update(GridNode *node)
{
    s32 cells[6];
    Transform *xf = node->xf;

    if (node->cached_xf[9] == xf->pos.x &&
        node->cached_xf[10] == xf->pos.y &&
        node->cached_xf[11] == xf->pos.z) {
        if (Mat3_Equal((const Mat3 *)node->cached_xf, &xf->rot) != 0) {
            return 1;
        }
    }

    if (GridNode_GetCellRange((GridRange *)cells, (const GridNode *)node) == 0 &&
        (GridNode_HandleOutOfGrid((const GridRange *)cells, (GridNode *)node) == 0 ||
         GridNode_GetCellRange((GridRange *)cells, (const GridNode *)node) == 0)) {
        node->remove(node);
        node->cells[0] = GRID_CELL_NONE;
        return 0;
    }

    Mem_Copy(node->cached_xf, xf, 0x30);
    GridNode_Move(cells, node);
    return 1;
}
