#include "game.h"

/* Points a static body at a pose mixer, initialises the mixer from the motion and refreshes the body's pose.
 * Returns 0 and does nothing when any argument is missing. */
s32 Body_SetStaticPose(RigidBody *body, LibPoseMixer *mixer, void *motion)
{
    if (body == NULL || mixer == NULL || motion == NULL) {
        return 0;
    }
    Lib_PoseMixerInit(mixer, motion);
    body->control = (u8 *)mixer;
    Body_UpdateStaticPose(body);
    return 1;
}
