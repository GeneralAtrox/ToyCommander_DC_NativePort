#include "game.h"

/* Stands up the entity that owns the rigid body. unused_xf is not read. */
void Physics_StepUpright(Transform *unused_xf, RigidDynamics *dyn)
{
    Entity *owner;

    (void)unused_xf;
    owner = (Entity *)(uintptr_t)dyn->unknown_88;
    Entity_UprightBody(owner);
}
