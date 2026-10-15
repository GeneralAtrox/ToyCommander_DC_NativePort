#include "game.h"

/* Projects every joint of the node's mesh: the view-space vertices, screen points and normals go into the
 * g_mesh* buffers. Returns 1 when every vertex is in front of the camera. */
u32 MeshNode_ProjectFull(MeshNode *node)
{
    Mesh *mesh;
    const MeshJoint *meshJoints;
    JointXform *posedJoints;
    s32 jointCount;
    s32 i;
    u32 allInFront;
    const Vec3 *srcVertices;
    const Vec3 *srcNormals;
    Vec3 *dstVertices;
    ScreenPoint *dstScreen;
    Vec3 *dstNormals;

    mesh = node->mesh;
    meshJoints = MESH_JOINTS(mesh);
    posedJoints = MESH_NODE_JOINTS(node);
    jointCount = mesh->count_18;
    allInFront = 1u;

    srcVertices = MESH_POSITIONS(mesh);
    srcNormals = MESH_NORMALS(mesh);
    dstVertices = g_meshPositions;
    dstScreen = g_meshScreenPoints;
    dstNormals = g_meshNormals;

    Xmtrx_LoadTransform(&g_viewTransform);
    Xmtrx_Translate(&node->xform.pos);
    if (jointCount > 1) {
        Xmtrx_Push();
    }

    for (i = 0; i < jointCount; i++) {
        if (i > 0) {
            Xmtrx_LoadTop();
        }
        Xmtrx_MulTransform(&posedJoints[i].xform);
        Xmtrx_TransformDirs(&dstNormals, &srcNormals, meshJoints[i].normal_count);
        Xmtrx_Scale(posedJoints[i].scale, &dstNormals);
        allInFront &= (u32)Xmtrx_ProjectPointsKeepView(&dstScreen, &dstVertices, &srcVertices,
                                                       meshJoints[i].vertex_count);
    }

    if (jointCount > 1) {
        Xmtrx_Pop();
    }
    return allInFront;
}
