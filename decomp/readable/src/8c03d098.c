#include "game.h"

/* Stabilizes the body of the entity that owns dyn. The transform parameter is not used. */
void Physics_StepStabilize(Transform *unused_xf, RigidDynamics *dyn)
{
    Entity *owner;

    (void)unused_xf;
    owner = (Entity *)(uintptr_t)dyn->unknown_88;
    Entity_StabilizeBody(owner);
}
