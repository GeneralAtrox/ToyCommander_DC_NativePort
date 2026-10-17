#include "game.h"

/* Draws the slot's countdown caption, and the slot body with its light and camera when a body is set. */
void Menu_DrawSlotBodyCaption(void)
{
    Vec3 camera_target;
    u32 light_block[0x40];   /* a Light; Light_Init clears the whole 0x100-byte block */
    Light *light = (Light *)light_block;
    Transform light_xf;
    ColorRgbF light_color;
    char caption[24];
    LibAnimCtrl *anim_ctrl = (LibAnimCtrl *)g_menuSeqCtrl;
    RigidBody *body;
    s32 seconds_left;

    sh4_set_r(14, sh4_r(14));
    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);

    seconds_left = 5 - Shc_DivS32(1000, g_gameTime - g_menuShowSlotCaption);
    sprintf(caption, g_strIntFmt, seconds_left);

    sh4_set_r(14, sh4_r(14));
    Menu_DrawShadowText(caption, 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0,
                        1.1999999f, 500.0f, 100.0f, 0.99899995f);

    body = g_menuSlotBody2D;
    if (body != NULL) {
        Menu_ClearLights();

        Mat3_FromEuler(&light_xf.rot, 0, 0, 0);
        Vec3_SetAll(&light_xf.pos, 0.0f);
        light_xf.pos.z = 1000.0f;
        Vec3_SetAll((Vec3 *)&light_color, 1.0f);
        Light_Init(light, &light_xf, 0x80000004u, &light_color, 2400.0f, 4500.0f, 1.0f, 1.0f);
        Light_AddToList(light);

        Menu_SetPerspective(0, 0, sh4_ftrc(g_screenWidth), sh4_ftrc(g_screenHeight), 4000);

        Vec3_SetAll(&camera_target, 0.0f);
        Camera_SetOrbit(&camera_target, 0, 32767, 0, 1000.0f);

        Anim_Advance((MeshNode *)body, g_gameTime);

        sh4_set_r(14, sh4_r(14));
        MeshNode_DrawShared((MeshNode *)body, LIB_ANIM_POSE_BUF_JOINTS(anim_ctrl->out));
    }
}
