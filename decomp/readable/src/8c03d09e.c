#include "game.h"

/* Makes the body's pre-step hook the stabilize step and clears its post-step hook. */
void Body_UseStabilizeStep(RigidBody *body)
{
    RigidDynamics *dyn = &body->dyn;

    dyn->pre_step = (RigidStepFn)Physics_StepStabilize;
    dyn->post_step = NULL;
}
