#include "game.h"

/* Returns 1 when the node already covers the given cell range. */
static int GridNode_CellsEqual(const s32 *cells, const GridNode *node)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (cells[i] != node->cells[i]) {
            return 0;
        }
    }
    return 1;
}

/* Moves a grid node to a new cell range: unlinks it from its old cells, then links it into the new ones.
 * Nothing is done when the node is already there. */
void GridNode_Move(const s32 *cells, GridNode *node)
{
    if (GridNode_CellsEqual(cells, node)) {
        return;
    }
    node->remove(node);
    node->insert(cells, node);
}
