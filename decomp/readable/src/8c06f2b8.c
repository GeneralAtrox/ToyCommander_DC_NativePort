#include "game.h"

/* Unsigned tick count to f32 the way the SH4 does it: a signed FLOAT, plus 2^32 when the top bit is set. */
static f32 U32ToF32(u32 value)
{
    s32 signedValue = (s32)value;
    f32 result = (f32)signedValue;

    if (signedValue < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Blends the joint poses of a motion frame and a blend frame into out, weighted by the controller's blend weight. */
static void BlendFramePoses(LibAnimCtrl *ctrl, LibAnimPoseBuf *out, LibAnimPoseBuf *motionFrame,
                            LibAnimPoseBuf *blendFrame)
{
    f32 weight = ctrl->blend_weight;
    u32 motionJoints = ctrl->motion->node_count;
    u32 blendJoints = ctrl->blend_motion->node_count;
    u32 jointCount = (motionJoints >= blendJoints) ? blendJoints : motionJoints;

    JointPoses_Blend(jointCount, LIB_ANIM_POSE_BUF_JOINTS(out), LIB_ANIM_POSE_BUF_JOINTS(motionFrame),
                     LIB_ANIM_POSE_BUF_JOINTS(blendFrame), weight);
}

/* Sets the controller to the key frame at frame and the one after it, with their duration and start time.
 * With a blend motion, both motions' frames are blended into the from and to poses. */
void Lib_AnimCtrlSetFrame(LibAnimCtrl *ctrl, u32 frame, u32 startTime)
{
    if (ctrl->blend_motion == NULL) {
        u32 nextFrame = Anim_ReadFrame(ctrl->motion, frame, (AnimFrame *)ctrl->from);

        ctrl->frame = nextFrame;
        ctrl->next_frame = Anim_ReadFrame(ctrl->motion, nextFrame, (AnimFrame *)ctrl->to);
        ctrl->frame_duration = ctrl->to->duration;
        ctrl->start_time = startTime;
    } else {
        LibAnimPoseBuf motionFrame;
        LibAnimPoseBuf blendFrame;
        u32 toFrame;
        f32 weight;
        f32 blendPart;
        f32 duration;

        toFrame = Anim_ReadFrame(ctrl->motion, frame, (AnimFrame *)&motionFrame);
        Anim_ReadFrame(ctrl->blend_motion, frame, (AnimFrame *)&blendFrame);
        ctrl->frame = toFrame;
        BlendFramePoses(ctrl, ctrl->from, &motionFrame, &blendFrame);

        ctrl->next_frame = Anim_ReadFrame(ctrl->motion, toFrame, (AnimFrame *)&motionFrame);
        Anim_ReadFrame(ctrl->blend_motion, toFrame, (AnimFrame *)&blendFrame);

        /* The duration is a sum that may pass 2^31: such a sum wraps to a negative value. */
        weight = ctrl->blend_weight;
        blendPart = (1.0f - weight) * U32ToF32(blendFrame.duration);
        duration = sh4_fmac(U32ToF32(motionFrame.duration), weight, blendPart);
        if (duration > 2147483600.0f) {
            duration = duration + (-4294967300.0f);
        }
        ctrl->frame_duration = (u32)sh4_ftrc(duration);

        BlendFramePoses(ctrl, ctrl->to, &motionFrame, &blendFrame);
        ctrl->flags = motionFrame.flags;
        ctrl->start_time = startTime;
    }
    ctrl->phase = 0.0f;
}
