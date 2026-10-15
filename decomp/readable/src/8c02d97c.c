#include "game.h"

/* Draws the menu slot's 2D body: a light and an orbiting camera aimed at the origin, with the body's joint poses. */
void Menu_DrawSlotBody(void)
{
    Light light;
    Transform xf;
    ColorRgbF color;
    Vec3 target;
    JointPose *poses;
    f32 screen_height;
    f32 screen_width;
    s32 width;
    s32 height;

    if (g_menuSlotBody2D == NULL) {
        return;
    }

    Menu_ClearLights();

    Mat3_FromEuler(&xf.rot, 0, 0, 0);
    Vec3_SetAll(&xf.pos, 0.0f);
    xf.pos.z = 1000.0f;

    Vec3_SetAll((Vec3 *)&color, 1.0f);
    Light_Init(&light, &xf, LIGHT_ON | 0x4u, &color, 800.0f, 1500.0f, 1.0f, 1.0f);
    Light_AddToList(&light);

    screen_height = g_screenHeight;
    height = (s32)sh4_ftrc(screen_height);
    screen_width = g_screenWidth;
    width = (s32)sh4_ftrc(screen_width);
    Menu_SetPerspective(0, 0, width, height, 4000);

    Vec3_SetAll(&target, 0.0f);
    Camera_SetOrbit(&target, 0, 0x7fff, 0, 1000.0f);

    poses = (JointPose *)(uintptr_t)(*(u32 *)(g_menuSeqCtrl + 0x44) + 8u);
    MeshNode_DrawShared((MeshNode *)g_menuSlotBody2D, poses);
}
