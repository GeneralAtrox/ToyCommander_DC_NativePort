#include "game.h"

/* Draws the entity's shadow: its shadow mesh, posed with the body's rotation and dropped onto the ground below
 * the body, drawn as a modifier volume. Nothing is drawn when the probe finds no ground. */
void Entity_DrawShadow(Entity *e)
{
    EntityExtBase *ext;
    s32 mesh_id;
    RigidBody *body;
    Mesh *mesh;
    JointPose *entity_poses;
    JointPose *shadow_poses;
    Transform frame;
    f32 probe_dist;
    PosedMeshNode posed;
    MeshNode *node;

    ext = e->ext.base;
    mesh_id = ENTITY_EXT_SHADOW_MESH(ext);
    if (mesh_id <= 0) {
        return;
    }

    body = e->body;
    mesh = World_GetMesh(mesh_id);
    if (mesh == NULL) {
        return;
    }

    entity_poses = Entity_GetJointPoses(e);
    if (entity_poses != NULL) {
        Mat3_FromEuler(&frame.rot, entity_poses[1].rot_x, entity_poses[1].rot_y, entity_poses[1].rot_z);
        Mat3_Mul(&frame.rot, &body->xform.rot, &frame.rot);
    } else {
        frame.rot = body->xform.rot;
    }

    probe_dist = Entity_ProbeDown(e, &frame);
    if (!(GRID_PROBE_FAR > probe_dist)) {
        return;
    }

    node = &posed.node;
    node->xform.rot = body->xform.rot;
    node->flags = MESH_NODE_CULL | MESH_NODE_VISIBLE;
    node->mesh = mesh;
    node->data_38 = NULL;
    node->scratch = NULL;
    node->points = NULL;

    if (body->model != NULL) {
        if (body->node_flags & MESH_NODE_POS_SET) {
            Xmtrx_LoadTransform(&body->xform);
            Xmtrx_TranslateNeg(&body->model->offset);
            Xmtrx_StoreTranslation(&node->xform.pos);
        } else {
            node->xform.pos = body->xform.pos;
        }
    }

    shadow_poses = g_shadowPoses;
    JointPoses_Reset(SHADOW_POSE_COUNT, shadow_poses);
    if (entity_poses != NULL) {
        shadow_poses[1] = entity_poses[1];
    }
    shadow_poses[3].pos.y = SHADOW_DROP_BASE - probe_dist;

    MeshNode_PoseJoints(node, shadow_poses);
    MeshNode_TryDrawModVol(node);
}
