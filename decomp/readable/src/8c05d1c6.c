#include "game.h"

/* Puts the node's world transform in XMTRX (the view transform moved to the node position), then transforms
 * each joint's normals into g_meshNormals and its vertices into g_meshPositions. With several joints the
 * matrix is pushed first and reloaded for each joint. */
void MeshNode_ToViewSpace(MeshNode *node)
{
    Mesh *mesh = node->mesh;
    const MeshJoint *joints = MESH_JOINTS(mesh);
    JointXform *joint_xfs = MESH_NODE_JOINTS(node);
    s32 joint_count = mesh->count_18;
    Vec3 *normals_dst = g_meshNormals;
    const Vec3 *normals_src = MESH_NORMALS(mesh);
    Vec3 *positions_dst = g_meshPositions;
    const Vec3 *positions_src = MESH_POSITIONS(mesh);
    s32 joint_index;
    s32 vertex_count;

    Xmtrx_LoadTransform(&g_viewTransform);
    Xmtrx_Translate(&node->xform.pos);

    if (joint_count != 1) {
        Xmtrx_Push();
    }

    for (joint_index = 0; joint_index < joint_count; joint_index++) {
        if (joint_index != 0) {
            Xmtrx_LoadTop();
        }

        Xmtrx_MulTransform(&joint_xfs[joint_index].xform);
        Xmtrx_TransformDirs(&normals_dst, &normals_src, joints[joint_index].normal_count);
        vertex_count = joints[joint_index].vertex_count;

        /* Scale's r4 is the normal cursor's address, as in raw.c. */
        Xmtrx_Scale(joint_xfs[joint_index].scale, (const void *)&normals_dst);
        Xmtrx_TransformPoints(&positions_dst, &positions_src, vertex_count);
    }

    if (joint_count != 1) {
        Xmtrx_Pop();
    }
}
