#include "game.h"

/* Stops or resumes the animation of a body's controller. Stopping clears its blend and motion. Returns 0 when the
 * body has no controller. */
s32 Body_SetAnimStopped(RigidBody *body, s32 stopped)
{
    u8 *anim;
    u32 flags;

    if (body == NULL) {
        return 0;
    }
    anim = body->control;
    if (anim == NULL) {
        return 0;
    }
    if (stopped == 0) {
        flags = ANIM_CTRL_FLAGS(anim);
        flags = flags | ANIM_CTRL_PLAYING;
        flags = flags & ~ANIM_CTRL_STOPPED;
    } else {
        ANIM_CTRL_BLEND(anim) = 0;
        ANIM_CTRL_MOTION(anim) = NULL;
        flags = ANIM_CTRL_FLAGS(anim);
        flags = flags | ANIM_CTRL_STOPPED;
        flags = flags & ~ANIM_CTRL_PLAYING;
    }
    ANIM_CTRL_FLAGS(anim) = flags;
    return 1;
}
