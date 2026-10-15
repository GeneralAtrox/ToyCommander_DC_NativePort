#include "game.h"

/* Prunes the cells of an entity node, or of a light node while its owner's grid is on. */
void GridNode_PruneCells(GridNode *node)
{
    Entity *owner;
    s32 grid_on;

    if (node->type == GRID_NODE_ENTITY) {
        GridNode_PruneEntityCells(node);
        return;
    }
    if (node->type != GRID_NODE_LIGHT) {
        return;
    }

    owner = (Entity *)node->owner;
    grid_on = owner->ext.base->grid_on;
    if (grid_on == 1 || grid_on == 2 || grid_on == 3) {
        GridNode_PruneLightCells(node);
    }
}
