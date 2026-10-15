#include "game.h"

/* Draws an entity's shadow: its shadow mesh, posed on the body's rotation and dropped onto the ground found
 * by a probe straight down, drawn as a modifier volume. Nothing is drawn when the probe finds no ground. */
void Entity_DrawShadow(Entity *e)
{
    MeshNode *body;
    Mesh *mesh;
    JointPose *poses;
    JointPose *shadow_poses;
    Transform probe_frame;
    MeshNode node;
    f32 ground_y;
    s32 mesh_id;

    mesh_id = ENTITY_EXT_SHADOW_MESH(e->ext.base);
    if (mesh_id <= 0) {
        return;
    }

    body = (MeshNode *)e->body;
    mesh = World_GetMesh(mesh_id);
    if (mesh == NULL) {
        return;
    }

    poses = Entity_GetJointPoses(e);
    if (poses != NULL) {
        Mat3_FromEuler(&probe_frame.rot, poses[1].rot_x, poses[1].rot_y, poses[1].rot_z);
        Mat3_Mul(&probe_frame.rot, &body->xform.rot, &probe_frame.rot);
    } else {
        probe_frame.rot = body->xform.rot;
    }

    ground_y = Entity_ProbeDown(e, &probe_frame);
    if (!(GRID_PROBE_FAR > ground_y)) {
        return;
    }

    node.xform.rot = body->xform.rot;
    node.flags = SHADOW_NODE_FLAGS;
    node.mesh = mesh;
    node.data_38 = NULL;
    node.scratch = NULL;
    node.points = NULL;
    if (body->mesh != NULL) {
        if ((body->flags & MESH_NODE_POS_SET) != 0) {
            Xmtrx_LoadTransform(&body->xform);
            Xmtrx_TranslateNeg(&body->mesh->offset);
            Xmtrx_StoreTranslation(&node.xform.pos);
        } else {
            node.xform.pos = body->xform.pos;
        }
    }

    shadow_poses = g_shadowPoses;
    JointPoses_Reset(SHADOW_POSE_COUNT, shadow_poses);
    if (poses != NULL) {
        shadow_poses[1] = poses[1];
    }
    shadow_poses[3].pos.y = SHADOW_DROP_BASE - ground_y;

    MeshNode_PoseJoints(&node, shadow_poses);
    MeshNode_TryDrawModVol(&node);
}
