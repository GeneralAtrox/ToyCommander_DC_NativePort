#include "game.h"

/* Draws the front-end extra model: a light and the perspective are set up, then the model is drawn
 * from a camera orbiting its origin at 600 units. */
void Menu_DrawExtraModel(void)
{
    Transform xf;
    Vec3 target;
    ColorRgbF color;
    Light light;
    s32 width;
    s32 height;
    u32 poses_addr;

    Menu_ClearLights();

    Mat3_FromEuler(&xf.rot, 0, 0, 0);
    Vec3_SetAll(&xf.pos, 0.0f);
    xf.pos.z = 1000.0f;
    Vec3_SetAll((Vec3 *)&color, 1.0f);
    Light_Init(&light, &xf, LIGHT_ON | 0x4u, &color, 2400.0f, 4500.0f, 1.0f, 1.0f);
    Light_AddToList(&light);

    width = sh4_ftrc(g_screenWidth);
    height = sh4_ftrc(g_screenHeight);
    Menu_SetPerspective(0, 0, width, height, 4000);

    Vec3_SetAll(&target, 0.0f);
    Camera_SetOrbit(&target, 0, 0x7fff, 0, 600.0f);

    /* Word 0x44 of the model's animation control block (no field name yet) points at the poses. */
    poses_addr = *(u32 *)(g_menuExtraModel.ctrl + 0x44);
    MeshNode_DrawShared(&g_menuExtraModel.node.node, (JointPose *)(uintptr_t)(poses_addr + 8u));
}
