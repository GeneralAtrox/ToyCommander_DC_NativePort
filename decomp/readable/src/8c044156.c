#include "game.h"

/* Links a grid node into the spatial grid. GridNode_GetCellRange computes the node's cell range; when there is none the
 * node is marked as not in the grid. Otherwise the node's insert callback links it into those cells. */
u32 GridNode_Insert(GridNode *node)
{
    s32 cells[6];

    if (GridNode_GetCellRange((GridRange *)cells, (const GridNode *)node) == 0) {
        node->cells[0] = GRID_CELL_NONE;
        return 0;
    }
    node->insert(cells, node);
    GridNode_PruneCells((GridNode *)node);
    return 1;
}
