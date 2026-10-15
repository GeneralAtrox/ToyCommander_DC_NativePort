#include "game.h"

/* Re-links an entity's grid node around the grid update phase. Entities with ENTITY_STATE_NO_GRID are kept
 * out of the grid: their node is marked as not in any cell. */
void Entity_UpdateGrid(Entity *entity)
{
    Entity_UpdateMesh(entity, ENTITY_GRID_PHASE_BEFORE);

    if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0) {
        GridNode_Insert(&entity->grid);
    } else {
        entity->grid.cells[0] = GRID_CELL_NONE;
    }

    Entity_UpdateMesh(entity, ENTITY_GRID_PHASE_AFTER);
}
