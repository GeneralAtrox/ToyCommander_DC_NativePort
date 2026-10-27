#include "game.h"

/* Converts an unsigned 32-bit count to f32 (the SH4 converts signed words only). */
static f32 u32_to_f32(u32 value)
{
    f32 result;

    result = (f32)(s32)value;
    if ((s32)value < 0) {
        result = result + 4294967296.0f;
    }
    return result;
}

/* Advances a motion playback controller by time. A held controller keeps its pose and drops its root motion.
 * Otherwise the pose is blended between the from and to key frames, and new key frames are read while the
 * elapsed time runs past the to frame. */
void Lib_AnimCtrlUpdate(LibAnimCtrl *ctrl, u32 time)
{
    Transform xf;
    LibAnimPoseBuf motion_frame;
    LibAnimPoseBuf blend_frame;
    LibAnimPoseBuf *old_from;
    f32 elapsed;
    f32 duration_f;
    f32 progress;
    f32 weight;
    f32 offset;
    f32 blended;
    f32 blend_weight;
    f32 motion_duration_f;
    f32 blend_duration_f;
    u32 next_index;

    if ((ctrl->flags & LIB_ANIM_CTRL_HOLD) != 0u) {
        Mat3_SetScale(&ctrl->root.rot, 1.0f);
        ctrl->root.pos.x = 0.0f;
        ctrl->root.pos.y = 0.0f;
        ctrl->root.pos.z = 0.0f;
        ctrl->start_time = time;
        ctrl->phase = 0.0f;
        return;
    }

    Mat3_SetScale(&xf.rot, 1.0f);
    xf.pos.x = 0.0f;
    xf.pos.y = 0.0f;
    xf.pos.z = 0.0f;
    ctrl->flags &= ~(u32)(LIB_ANIM_CTRL_WRAPPED | LIB_ANIM_CTRL_NEW_FRAME);

    elapsed = u32_to_f32(time - ctrl->start_time);
    duration_f = u32_to_f32(ctrl->frame_duration);
    progress = elapsed / duration_f;

    if (progress > 1.0f) {
        weight = 1.0f - ctrl->phase;
        for (;;) {
            Lib_TransformApplyPoseScaled(&xf, LIB_ANIM_POSE_BUF_JOINTS(ctrl->to), weight);

            if ((ctrl->flags & LIB_ANIM_CTRL_AT_END) != 0u) {
                ctrl->flags = (ctrl->flags | LIB_ANIM_CTRL_WRAPPED) & ~(u32)LIB_ANIM_CTRL_AT_END;
                if ((ctrl->flags & LIB_ANIM_CTRL_ONE_SHOT) != 0u) {
                    ctrl->flags |= LIB_ANIM_CTRL_HOLD;
                    ctrl->flags &= ~(u32)LIB_ANIM_CTRL_ONE_SHOT;
                    break;
                }
            }

            elapsed = elapsed - u32_to_f32(ctrl->frame_duration);

            old_from = ctrl->from;
            ctrl->from = ctrl->to;
            ctrl->to = old_from;

            if (ctrl->blend_motion == NULL) {
                ctrl->flags |= Anim_DispatchEvents(ctrl->motion, ctrl->frame);
                ctrl->frame = ctrl->next_frame;
                ctrl->next_frame = Anim_ReadFrame(ctrl->motion, ctrl->next_frame, (AnimFrame *)ctrl->to);
                ctrl->frame_duration = ctrl->to->duration;
                ctrl->flags |= ctrl->to->flags;
            } else {
                ctrl->flags |= Anim_DispatchEvents(ctrl->motion, ctrl->frame);
                ctrl->flags |= Anim_DispatchEvents(ctrl->blend_motion, ctrl->frame);
                next_index = Anim_ReadFrame(ctrl->motion, ctrl->next_frame, (AnimFrame *)&motion_frame);
                (void)Anim_ReadFrame(ctrl->blend_motion, ctrl->next_frame, (AnimFrame *)&blend_frame);
                ctrl->frame = ctrl->next_frame;
                ctrl->next_frame = next_index;

                blend_weight = ctrl->blend_weight;
                motion_duration_f = u32_to_f32(motion_frame.duration);
                blend_duration_f = u32_to_f32(blend_frame.duration);
                blended = sh4_fmac(motion_duration_f, blend_weight, (1.0f - blend_weight) * blend_duration_f);
                if (blended > 2147483648.0f) {
                    blended = blended - 4294967296.0f;
                }
                ctrl->frame_duration = (u32)sh4_ftrc(blended);

                JointPoses_Blend(ctrl->motion->node_count,
                                 LIB_ANIM_POSE_BUF_JOINTS(ctrl->to),
                                 LIB_ANIM_POSE_BUF_JOINTS(&motion_frame),
                                 LIB_ANIM_POSE_BUF_JOINTS(&blend_frame),
                                 ctrl->blend_weight);
                ctrl->flags |= motion_frame.flags;
            }

            weight = 1.0f;
            if (!(elapsed > u32_to_f32(ctrl->frame_duration))) {
                break;
            }
        }

        ctrl->flags |= LIB_ANIM_CTRL_NEW_FRAME;
        if ((ctrl->flags & LIB_ANIM_CTRL_HOLD) != 0u) {
            ctrl->start_time = time;
            progress = 1.0f;
            ctrl->phase = 1.0f;
            ctrl->frame_duration = 1u;
        } else {
            duration_f = u32_to_f32(ctrl->frame_duration);
            progress = elapsed / duration_f;
            offset = duration_f * progress;
            if (!(offset < 2147483648.0f)) {
                offset = offset - 4294967296.0f;
            }
            ctrl->start_time = time - (u32)sh4_ftrc(offset);
            ctrl->phase = 0.0f;
        }
    }

    JointPoses_Lerp(ctrl->motion->node_count,
                    LIB_ANIM_POSE_BUF_JOINTS(ctrl->out),
                    LIB_ANIM_POSE_BUF_JOINTS(ctrl->from),
                    LIB_ANIM_POSE_BUF_JOINTS(ctrl->to),
                    progress);
    Lib_TransformApplyPoseScaled(&xf, LIB_ANIM_POSE_BUF_JOINTS(ctrl->to), progress - ctrl->phase);
    ctrl->root = xf;
    ctrl->phase = progress;
}
