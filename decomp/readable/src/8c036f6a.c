#include "game.h"

/* Updates the mesh and grid node of each list B entity whose body is not disabled and which is not halted. */
void Units_UpdateListBMeshes(void)
{
    GameWorld *world;
    Entity *entity;

    world = g_world;
    if (world->list_b_count == 0) {
        return;
    }

    entity = world->list_b;
    while (entity != NULL) {
        if ((entity->state_flags & ENTITY_STATE_HALTED) == 0 &&
            (entity->body->flags & RIGID_DISABLED) == 0) {
            Entity_UpdateMesh(entity, ENTITY_GRID_PHASE_BEFORE);
            if ((entity->state_flags & ENTITY_STATE_NO_GRID) == 0) {
                GridNode_Update(&entity->grid);
            }
        }
        entity = entity->ext.b->next;
    }
}
