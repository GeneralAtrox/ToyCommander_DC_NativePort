#include "game.h"

/* Draws the HUD direction arrow for a viewport: a small mesh placed in front of the camera, turned to point at
 * the world's target. The arrow's rotation is kept in the world (arrow_rot) and eased towards the aim. */
void Hud_DrawDirectionArrow(Viewport *vp)
{
    GameWorld *world = g_world;
    Transform *body_xf = &vp->followed->body->xform;
    const Vec3 *target = world->target_pos;
    Vec3 to_target;
    Vec3 up;
    f32 len_sq;
    MeshNode node = {0};
    Mat3 *aim = &node.xform.rot;
    Transform cam_local = {0};
    Transform light_xf = {0};
    Light *light = &g_hudArrowLight.light;
    Vec3 *shared_scratch = (Vec3 *)g_sharedWorldHead;
    u32 saved_head[3];

    /* g_sharedWorldHead is borrowed as a Vec3 of 0.443137 for the duration of the draw, then restored. */
    saved_head[0] = g_sharedWorldHead[0];
    saved_head[1] = g_sharedWorldHead[1];
    saved_head[2] = g_sharedWorldHead[2];
    shared_scratch->x = 0.443137f;
    shared_scratch->y = 0.443137f;
    shared_scratch->z = 0.443137f;

    if (world->arrow_rot_valid == 0u) {
        world->arrow_rot = body_xf->rot;
        world->arrow_rot_valid = 1u;
    }

    to_target.x = target->x - body_xf->pos.x;
    to_target.y = target->y - body_xf->pos.y;
    to_target.z = target->z - body_xf->pos.z;
    len_sq = Vec3_LengthSq(&to_target);

    if (40000.0f > len_sq) {
        /* Close to the target: ease the arrow towards the body's own rotation. */
        Mat3_Slerp(aim, &world->arrow_rot, &body_xf->rot, 0.39999998f);
    } else {
        /* Far away: aim from the camera at the target, with the body's up axis. */
        to_target.x = target->x - vp->cam_xf.pos.x;
        to_target.y = target->y - vp->cam_xf.pos.y;
        to_target.z = target->z - vp->cam_xf.pos.z;
        Vec3_Normalize(&to_target, &to_target);
        up.x = body_xf->rot.row[0].y;
        up.y = body_xf->rot.row[1].y;
        up.z = body_xf->rot.row[2].y;
        Mat3_FromForwardUp(aim, &to_target, &up);
        Mat3_Transpose(aim, aim);
        Mat3_Slerp(aim, &world->arrow_rot, aim, 0.39999998f);
    }

    world->arrow_rot = *aim;
    node.xform.pos.x = 0.0f;
    node.xform.pos.y = 0.0f;
    node.xform.pos.z = 0.0f;

    Xmtrx_LoadMat3(&vp->cam_xf.rot);
    Xmtrx_TranslateXyz(0.0f, 0.0f, -10.0f);
    Xmtrx_StoreTransform(&cam_local);
    Projection_Apply(&vp->inset);
    Camera_SetTransform(&cam_local);

    node.mesh = World_GetMesh((s32)(RES_SHARED_ID | 1u));
    node.flags = MESH_NODE_CULL | MESH_NODE_VISIBLE;
    node.data_38 = NULL;
    node.shapes = NULL;

    Light_SetList(NULL);

    /* An eighth of a turn about x. */
    Mat3_FromEuler(&light_xf.rot, ANGLE_QUARTER_TURN / 2, 0, 0);
    light_xf.pos.x = 0.0f;
    light_xf.pos.y = 0.0f;
    light_xf.pos.z = 0.0f;

    Mem_Zero(&g_hudArrowLight, 0x100u);
    light->xform = light_xf;
    light->flags = LIGHT_ON | LIGHT_DIRECTIONAL;
    light->color.r = 1.0f;
    light->color.g = 1.0f;
    light->color.b = 1.0f;
    Light_SetCone(light, 1.0f, 1.0f);
    Light_SetRange(light, 1.0f, 1.0f);
    Light_AddToList(light);

    Scratch_Mark();
    MeshNode_Update(&node, 0u, MESH_UPDATE_A | MESH_UPDATE_C);
    Scratch_Release();
    MeshNode_Draw(&node, 0u);

    Light_SetList(NULL);
    Projection_Apply(VIEWPORT_PROJ(vp));
    Camera_SetTransform(&vp->cam_xf);

    g_sharedWorldHead[0] = saved_head[0];
    g_sharedWorldHead[1] = saved_head[1];
    g_sharedWorldHead[2] = saved_head[2];
}
