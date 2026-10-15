#include "game.h"

/* Copies a joint's transform into xf, with its rotation scaled by the joint's scale. */
static void joint_transform_scaled(Transform *xf, const JointXform *joint)
{
    *xf = joint->xform;
    Mat3_Scale(&xf->rot, &xf->rot, joint->scale);
}

/* Copies the mesh's shapes into the scratch area, each posed by its joint, and poses the model points into
 * g_meshPositions. node->shapes and node->points point at the copies. */
u32 MeshNode_UpdateShapes(MeshNode *node)
{
    Mesh *mesh;
    JointXform *joints;
    const MeshJoint *joint_info;
    const MeshPointRef *point_refs;
    const MeshPointRef *ref;
    const JointXform *joint;
    const JointXform *src;
    const MeshJoint *info;
    Transform *point_out;
    Transform joint_xf;
    const u8 *shape_cursor;
    const Vec3 *point_cursor;
    Vec3 *position_cursor;
    s32 joint_count;
    s32 joint_index;
    s32 i;

    joints = MESH_NODE_JOINTS(node);
    node->shapes = (const BodyShape *)g_scratchCur;
    position_cursor = g_meshPositions;
    joint_transform_scaled(&joint_xf, joints);

    mesh = node->mesh;
    shape_cursor = (const u8 *)mesh + mesh->shape_offset;
    Shape_CopyTransformed(&g_scratchCur, &shape_cursor, &joint_xf, &joints->xform.rot, joints->scale);

    shape_cursor = (const u8 *)mesh + mesh->shapes_offset;
    joint_info = MESH_JOINTS(mesh);
    point_refs = MESH_POINT_REFS(mesh);
    point_cursor = (const Vec3 *)(point_refs + mesh->point_count);
    joint_count = mesh->count_18;

    for (joint_index = 0; joint_index == 0 || joint_index < joint_count; joint_index++) {
        joint = joints + joint_index;
        info = joint_info + joint_index;
        if (joint_index > 0 && (info->shape_count != 0 || info->point_vertex_count != 0)) {
            joint_transform_scaled(&joint_xf, joint);
        }
        for (i = 0; i < info->shape_count; i++) {
            Shape_CopyTransformed(&g_scratchCur, &shape_cursor, &joint_xf, &joint->xform.rot, joint->scale);
        }
        if (info->point_vertex_count != 0) {
            Xmtrx_LoadTransform(&joint_xf);
            Xmtrx_TransformPoints(&position_cursor, &point_cursor, info->point_vertex_count);
        }
    }

    if (mesh->point_count != 0) {
        point_out = (Transform *)g_scratchCur;
        node->points = point_out;
        for (i = 0; i < mesh->point_count; i++) {
            ref = point_refs + i;
            src = joints + ref->joint;
            point_out->rot = src->xform.rot;
            point_out->pos = g_meshPositions[ref->pos];
            point_out++;
        }
        g_scratchCur = (u8 *)point_out;
    }
    return 1;
}
