#include "game.h"

/* Draws the HUD arrow that points from the viewport's followed body towards the world target. The arrow's
 * rotation eases towards the direction to the target (or towards the body's own rotation when the target is
 * close), and the arrow is lit by a directional light of its own. */
void Hud_DrawDirectionArrow(Viewport *vp)
{
    GameWorld *world = g_world;
    RigidBody *body = vp->followed->body;
    const Vec3 *target = world->target_pos;
    ColorRgbF *ambient = (ColorRgbF *)(void *)g_ambientLight;
    Light *light = &g_hudArrowLight.light;
    u32 saved_ambient[3];
    Vec3 to_target;
    Vec3 up;
    f32 len_sq;
    const Mat3 *target_rot;
    Transform light_xf;
    Transform arrow_view;
    PosedMeshNode arrow;

    saved_ambient[0] = g_ambientLight[0];
    saved_ambient[1] = g_ambientLight[1];
    saved_ambient[2] = g_ambientLight[2];
    ambient->r = 0.443137f;
    ambient->g = 0.443137f;
    ambient->b = 0.443137f;

    to_target.x = target->x - body->xform.pos.x;
    to_target.y = target->y - body->xform.pos.y;
    to_target.z = target->z - body->xform.pos.z;

    if (world->arrow_rot_valid == 0u) {
        world->arrow_rot = body->xform.rot;
        world->arrow_rot_valid = 1u;
    }

    len_sq = Vec3_LengthSq(&to_target);
    if (40000.0f > len_sq) {
        target_rot = &body->xform.rot;
    } else {
        to_target.x = target->x - vp->cam_xf.pos.x;
        to_target.y = target->y - vp->cam_xf.pos.y;
        to_target.z = target->z - vp->cam_xf.pos.z;
        Vec3_Normalize(&to_target, &to_target);

        up.x = body->xform.rot.row[0].y;
        up.y = body->xform.rot.row[1].y;
        up.z = body->xform.rot.row[2].y;
        Mat3_FromForwardUp(&arrow.node.xform.rot, &to_target, &up);
        Mat3_Transpose(&arrow.node.xform.rot, &arrow.node.xform.rot);
        target_rot = &arrow.node.xform.rot;
    }
    Mat3_Slerp(&arrow.node.xform.rot, &world->arrow_rot, target_rot, 0.39999998f);

    world->arrow_rot = arrow.node.xform.rot;
    arrow.node.xform.pos.x = 0.0f;
    arrow.node.xform.pos.y = 0.0f;
    arrow.node.xform.pos.z = 0.0f;

    /* The arrow sits 10 units in front of the viewport's camera. */
    Xmtrx_LoadMat3(&vp->cam_xf.rot);
    Xmtrx_TranslateXyz(0.0f, 0.0f, -10.0f);
    Xmtrx_StoreTransform(&arrow_view);
    Projection_Apply(&vp->inset);
    Camera_SetTransform(&arrow_view);

    arrow.node.mesh = World_GetMesh((s32)(RES_SHARED_ID | 1u));
    arrow.node.flags = MESH_NODE_CULL | MESH_NODE_VISIBLE;
    arrow.node.data_38 = NULL;
    arrow.node.shapes = NULL;

    Light_SetList(NULL);
    Mat3_FromEuler(&light_xf.rot, 0x2000, 0, 0);
    light_xf.pos.x = 0.0f;
    light_xf.pos.y = 0.0f;
    light_xf.pos.z = 0.0f;
    Mem_Zero(&g_hudArrowLight, sizeof(g_hudArrowLight));
    light->xform = light_xf;
    light->flags = LIGHT_ON | LIGHT_DIRECTIONAL;
    light->color.r = 1.0f;
    light->color.g = 1.0f;
    light->color.b = 1.0f;
    Light_SetCone(light, 1.0f, 1.0f);
    Light_SetRange(light, 1.0f, 1.0f);
    Light_AddToList(light);

    Scratch_Mark();
    MeshNode_Update(&arrow.node, 0u, MESH_UPDATE_A | MESH_UPDATE_C);
    Scratch_Release();
    MeshNode_Draw(&arrow.node, 0u);

    Light_SetList(NULL);
    Projection_Apply(VIEWPORT_PROJ(vp));
    Camera_SetTransform(&vp->cam_xf);

    g_ambientLight[0] = saved_ambient[0];
    g_ambientLight[1] = saved_ambient[1];
    g_ambientLight[2] = saved_ambient[2];
}
