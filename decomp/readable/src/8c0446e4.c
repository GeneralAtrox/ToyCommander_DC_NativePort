#include "game.h"

/* Re-reads the grid cell range of a node after its transform may have moved. A node that gets a range is
 * moved to it and its cached transform is refreshed; a node without one is removed from the grid. */
s32 GridNode_Refresh(GridNode *node)
{
    GridRange range;
    s32 found;

    found = GridNode_GetCellRange(&range, node);
    if (found == 0) {
        node->remove(node);
        node->cells[0] = GRID_CELL_NONE;
        return 0;
    }

    (void)Mem_Copy(node->cached_xf, node->xf, sizeof(Transform));
    GridNode_Move(&range.min_x, node);
    return 1;
}
