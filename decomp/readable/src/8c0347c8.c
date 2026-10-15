#include "game.h"

/* Puts a body to sleep: sets RIGID_ASLEEP, restarts its still-frame count and clears its motion. */
void RigidBody_Sleep(RigidBody *body)
{
    body->flags |= RIGID_ASLEEP;
    body->still_frames = 0;
    RigidDynamics_ClearMotion(&body->dyn);
}
