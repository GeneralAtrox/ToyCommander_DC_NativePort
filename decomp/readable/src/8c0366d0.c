#include "game.h"

/* Per-frame update of a kind-5 entity. Does nothing when its body has no model. */
void Entity_FrameKind5(Entity *e)
{
    RigidBody *body = e->body;

    if (body->model == NULL) {
        return;
    }
    Entity_ClearHitRefs(e);
    Entity_UpdateAnim(e);
    Entity_ApplyAimJoints(e);
    Entity_UpdateLinks(e);
    Entity_UpdateTrack(e);
    Entity_StepGrid(e);
    Entity_UpdateAimJoints(e);
}
