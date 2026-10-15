#include "game.h"

/* Seeks the body's animation controller to frame, if the motion has that many frames.
 * Returns 1 when the frame was set, 0 when the body has no controller, motion or such frame. */
s32 Body_SetAnimFrame(RigidBody *body, u32 frame, u32 start_time)
{
    LibAnimCtrl *ctrl;
    const u8 *motion;
    u32 frame_count;

    if (body == NULL) {
        return 0;
    }
    ctrl = (LibAnimCtrl *)body->control;
    if (ctrl == NULL) {
        return 0;
    }
    motion = ANIM_CTRL_MOTION(ctrl);
    if (motion == NULL) {
        return 0;
    }
    frame_count = *(const u32 *)(motion + 0x4);
    if (frame >= frame_count) {
        return 0;
    }
    Lib_AnimCtrlSetFrame(ctrl, frame, start_time);
    return 1;
}
