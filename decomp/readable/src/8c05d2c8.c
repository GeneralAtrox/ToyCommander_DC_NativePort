#include "game.h"

/* Projects a mesh node to the screen. The view transform is moved to the node position, and each joint's
 * vertices are projected with the joint's own transform. Returns 1 when every point is in front of the camera. */
u32 MeshNode_Project(MeshNode *node)
{
    Mesh *mesh = node->mesh;
    JointXform *joint_xf = MESH_NODE_JOINTS(node);
    const MeshJoint *joint = MESH_JOINTS(mesh);
    const Vec3 *src = MESH_POSITIONS(mesh);
    ScreenPoint *screen = g_meshScreenPoints;
    s32 joint_count = mesh->count_18;
    s32 multi_joint = joint_count > 1;
    s32 joint_index;
    u32 all_in_front = 1;

    Xmtrx_LoadTransform(&g_viewTransform);
    Xmtrx_Translate(&node->xform.pos);
    if (multi_joint) {
        Xmtrx_Push();
    }

    for (joint_index = 0; joint_index < joint_count; joint_index++) {
        if (joint_index > 0) {
            Xmtrx_LoadTop();
        }
        Xmtrx_MulTransform(&joint_xf->xform);
        Xmtrx_Scale(joint_xf->scale, joint_xf);
        all_in_front &= Xmtrx_ProjectPoints(&screen, &src, joint->vertex_count);
        joint_xf++;
        joint++;
    }

    if (multi_joint) {
        Xmtrx_Pop();
    }
    return all_in_front;
}
