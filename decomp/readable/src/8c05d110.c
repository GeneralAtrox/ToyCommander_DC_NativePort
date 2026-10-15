#include "game.h"

/* Projects a mesh node's vertices to the screen and transforms its normals, joint by joint. The view transform
 * is loaded and moved to the node position; joints after the first are pushed on the matrix stack and
 * reloaded from it, and the stack is popped at the end. Returns 1 when the projection kept the result flag. */
u32 MeshNode_ProjectWithNormals(MeshNode *node)
{
    Mesh *mesh = node->mesh;
    JointXform *joint_xf = MESH_NODE_JOINTS(node);
    const MeshJoint *joint = MESH_JOINTS(mesh);
    ScreenPoint *screen_out = g_meshScreenPoints;
    Vec3 *normal_out = g_meshNormals;
    const Vec3 *normal_in = MESH_NORMALS(mesh);
    const Vec3 *position_in = MESH_POSITIONS(mesh);
    u32 joints_after;
    u32 pushed;
    u32 result = 1u;

    Xmtrx_LoadTransform(&g_viewTransform);
    Xmtrx_Translate(&node->xform.pos);

    joints_after = (u32)mesh->count_18 - 1u;
    pushed = 0u;
    if (joints_after != 0u) {
        Xmtrx_Push();
        pushed = 1u;
    }

    for (;;) {
        Xmtrx_MulTransform(&joint_xf->xform);
        Xmtrx_TransformDirs(&normal_out, &normal_in, joint->normal_count);
        /* The original leaves the normal cursor's address in r4 for this call; Xmtrx_Scale passes it on. */
        Xmtrx_Scale(joint_xf->scale, &normal_out);
        result &= Xmtrx_ProjectPoints(&screen_out, &position_in, joint->vertex_count);
        if (joints_after == 0u) {
            break;
        }
        joints_after -= 1u;
        Xmtrx_LoadTop();
        joint_xf += 1;
        joint += 1;
    }

    if (pushed != 0u) {
        Xmtrx_Pop();
    }
    return result;
}
