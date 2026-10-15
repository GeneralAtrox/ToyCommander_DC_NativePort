#include "game.h"

/* Poses the joints of a mesh into the scratch area at g_scratchCur (kept in node->joints). Joint 0 is the node
 * transform moved by -offset and scaled to unit length; each later joint starts from its parent's transform,
 * moved by its offset scaled by the parent's scale. poses[1 + i], when given, moves joint i. */
u32 MeshNode_PoseJoints(MeshNode *node, const JointPose *poses)
{
    JointXform *joint;
    JointXform *parent;
    const JointPose *pose;
    const MeshJoint *mesh_joint;
    Mesh *mesh;
    const void *scale_arg;
    f32 scale;
    s32 joint_count;
    s32 joint_index;

    joint = (JointXform *)g_scratchCur;
    MESH_NODE_JOINTS(node) = joint;
    mesh = node->mesh;
    if (joint == NULL || mesh == NULL) {
        return 0;
    }

    pose = NULL;
    if (poses != NULL) {
        pose = poses + 1;
    }

    Xmtrx_LoadMat3(&node->xform.rot);
    /* The original passes r4 on to Xmtrx_Scale: the offset's address when it was added, else the node. */
    scale_arg = node;
    if ((node->flags & MESH_NODE_POS_SET) != 0) {
        Xmtrx_TranslateNeg(&mesh->offset);
        scale_arg = &mesh->offset;
    }
    scale = sh4_fsqrt_rm(Xmtrx_AxisZLengthSq());
    Xmtrx_Scale(1.0f / scale, scale_arg);

    mesh_joint = MESH_JOINTS(mesh);
    joint_count = mesh->count_18;
    if (joint_count < 1) {
        joint_count = 1;
    }
    for (joint_index = 0; joint_index < joint_count; joint_index++) {
        if (joint_index > 0) {
            mesh_joint++;
            parent = MESH_NODE_JOINTS(node) + mesh_joint->parent;
            scale = parent->scale;
            Xmtrx_LoadTransform(&parent->xform);
            VecAcc_Load(&mesh_joint->offset);
            VecAcc_Scale(scale);
            Xmtrx_TranslateAcc();
        }
        if (poses != NULL) {
            Xmtrx_Translate(&pose->pos);
            Xmtrx_RotateYXZ(pose->rot_x, pose->rot_y, pose->rot_z);
            scale = scale * pose->scale;
            pose++;
        }
        Xmtrx_StoreTransform(&joint->xform);
        joint->scale = scale;
        joint++;
    }

    g_scratchCur = (u8 *)joint;
    return 1;
}
