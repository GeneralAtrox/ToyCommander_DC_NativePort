#include "game.h"

/* Pre-step hook of a ballistic body: applies the forces of its owner's projectile with no clear. */
void Physics_PreStepBallistic(Transform *unused_xf, RigidDynamics *dyn)
{
    (void)unused_xf;
    struct Projectile *owner = (struct Projectile *)(uintptr_t)dyn->unknown_88;

    Physics_ApplyForcesBallistic(owner, dyn, 0);
}
