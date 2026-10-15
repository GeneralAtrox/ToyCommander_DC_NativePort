#include "game.h"

/* Runs the per-step grid update for an entity that has a body model and was changed this step. */
void Entity_StepGrid(Entity *e)
{
    s32 param_1 = (s32)(uintptr_t)e;
    Entity *entity = e;
    RigidBody *body = entity->body;

    if (body->model == NULL) {
        return;
    }
    if (entity->event_flags == 0) {
        return;
    }

    Entity_UpdateMesh((Entity *)(uintptr_t)param_1, ENTITY_GRID_PHASE_BEFORE);

    if ((entity->state_flags & ENTITY_STATE_NO_GRID) != 0) {
        return;
    }

    GridNode_Update(&entity->grid);
}
