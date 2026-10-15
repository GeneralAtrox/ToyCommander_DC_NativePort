#include "game.h"

/* Draws the slot caption: a gradient backdrop, the seconds left as a shadowed text line, then the slot's body
 * under a light and a perspective camera. */
void Menu_DrawSlotBodyCaption(void)
{
    Light light;
    Transform light_xf;
    ColorRgbF light_color;
    Vec3 orbit_target;
    char caption[16];
    s32 seconds_left;

    sh4_set_r(14, sh4_r(14));
    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);

    seconds_left = 5 - Shc_DivS32(1000, (s32)(g_gameTime - g_menuShowSlotCaption));
    sprintf(caption, g_strIntFmt, seconds_left);

    sh4_set_r(14, sh4_r(14));
    Menu_DrawShadowText(caption, 0, 1u, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0, 1.1999999f, 500.0f, 100.0f,
                        0.99899995f);

    if (g_menuSlotBody2D != NULL) {
        Menu_ClearLights();
        Mat3_FromEuler(&light_xf.rot, 0, 0, 0);
        Vec3_SetAll(&light_xf.pos, 0.0f);
        light_xf.pos.z = 1000.0f;
        Vec3_SetAll((Vec3 *)&light_color, 1.0f);
        Light_Init(&light, &light_xf, LIGHT_ON | 0x4u, &light_color, 2400.0f, 4500.0f, 1.0f, 1.0f);
        Light_AddToList(&light);

        Menu_SetPerspective(0, 0, sh4_ftrc(g_screenWidth), sh4_ftrc(g_screenHeight), 4000);

        Vec3_SetAll(&orbit_target, 0.0f);
        Camera_SetOrbit(&orbit_target, 0, 32767, 0, 1000.0f);

        Anim_Advance((MeshNode *)g_menuSlotBody2D, g_gameTime);
        sh4_set_r(14, sh4_r(14));
        MeshNode_DrawShared((MeshNode *)g_menuSlotBody2D,
                            (JointPose *)(uintptr_t)(*(u32 *)(g_menuSeqCtrl + 0x44) + 8u));
    }
}
