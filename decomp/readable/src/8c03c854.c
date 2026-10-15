#include "game.h"

/* Installs the K11 physics step as the body's pre-step hook and clears its post-step hook. */
void Body_UseK11Step(RigidBody *body)
{
    RigidDynamics *dyn = &body->dyn;

    dyn->pre_step = Physics_StepK11;
    dyn->post_step = NULL;
}
