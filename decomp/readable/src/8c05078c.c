#include "game.h"

/* Advances a mesh node's animation to time and applies the root motion. Returns the controller's flags
 * (ANIM_CTRL_ENDED is set once the motion has reached its end). The joint poses past the shown joints are reset. */
u32 Anim_Advance(MeshNode *node, u32 time)
{
    LibAnimCtrl *ctrl;
    Mesh *mesh;
    JointPose *poses;
    u32 joint_limit;
    u32 joint_count;
    u32 n;

    if (node == NULL) {
        return 0;
    }
    ctrl = (LibAnimCtrl *)node->data_38;
    if (ctrl == NULL) {
        return 0;
    }
    if (ANIM_CTRL_MOTION(ctrl) == NULL) {
        return 0;
    }
    if (time < ANIM_CTRL_START_TIME(ctrl)) {
        ANIM_CTRL_START_TIME(ctrl) = time;
        return 0;
    }

    mesh = node->mesh;
    joint_limit = ANIM_CTRL_JOINT_LIMIT(ctrl);
    if (mesh == NULL) {
        ANIM_CTRL_JOINTS_SHOWN(ctrl) = joint_limit;
    } else if (joint_limit >= (u32)mesh->count_18) {
        ANIM_CTRL_JOINTS_SHOWN(ctrl) = (u32)mesh->count_18;
    } else {
        ANIM_CTRL_JOINTS_SHOWN(ctrl) = joint_limit;
    }

    Lib_AnimCtrlUpdate(ctrl, time);
    Lib_AnimCtrlApplyRootMatrix(ctrl, (f32 *)node);

    mesh = node->mesh;
    if (mesh == NULL) {
        return ANIM_CTRL_FLAGS(ctrl);
    }
    joint_count = ANIM_CTRL_JOINTS_SHOWN(ctrl);
    if (joint_count >= (u32)mesh->count_18) {
        return ANIM_CTRL_FLAGS(ctrl);
    }

    poses = ANIM_CTRL_POSES(ctrl);
    for (n = joint_count; n < (u32)mesh->count_18; n++) {
        JointPose_Reset(&poses[1 + n]);
    }
    return ANIM_CTRL_FLAGS(ctrl);
}
