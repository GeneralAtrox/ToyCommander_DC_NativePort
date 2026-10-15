#include "game.h"

/* Relights an entity's mesh after its lights change. Bodies without a model have no mesh to relight. */
void Entity_RelightMesh(Entity *e)
{
    RigidBody *body = e->body;

    if (body->model == NULL) {
        return;
    }
    Entity_UpdateMesh(e, ENTITY_GRID_PHASE_AFTER);
}
