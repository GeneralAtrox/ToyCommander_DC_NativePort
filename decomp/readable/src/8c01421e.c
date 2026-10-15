#include "game.h"

/* Steps a tracked ground unit's physics: the owning entity of the body does its K10 physics step. */
void Physics_StepK10(Transform *unused_xf, RigidDynamics *dyn)
{
    Entity *owner;

    (void)unused_xf;
    owner = RIGID_DYN_OWNER(dyn);
    Unit_StepK10Physics(owner);
}
