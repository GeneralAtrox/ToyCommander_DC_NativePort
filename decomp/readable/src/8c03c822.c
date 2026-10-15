#include "game.h"

/* Steps the unit that owns this rigid body's dynamics. */
void Physics_StepK11(Transform *unused_xf, RigidDynamics *dyn)
{
    Entity *owner;

    (void)unused_xf;
    owner = (Entity *)(uintptr_t)dyn->unknown_88;

    Unit_StepK11Physics(owner);
}
