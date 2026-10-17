#include "game.h"

/* Sets up the lighting, perspective and camera of the front-end extra model, then draws it. */
void Menu_DrawExtraModel(void)
{
    Vec3 orbit_target;
    u8 light_block[0x100];      /* a LightBlock: Light_Init clears 0x100 bytes */
    Light *light;
    ColorRgbF light_color;
    Transform light_xf;
    s32 screen_height;
    s32 screen_width;
    u32 pose_buf_addr;
    LibAnimPoseBuf *pose_buf;

    light = (Light *)light_block;

    Menu_ClearLights();

    Mat3_FromEuler(&light_xf.rot, 0, 0, 0);
    Vec3_SetAll(&light_xf.pos, 0.0f);
    light_xf.pos.z = 1000.0f;

    Vec3_SetAll((Vec3 *)&light_color, 1.0f);
    Light_Init(light, &light_xf, LIGHT_ON | 0x4u, &light_color, 2400.0f, 4500.0f, 1.0f, 1.0f);
    Light_AddToList(light);

    screen_height = sh4_ftrc(g_screenHeight);
    screen_width = sh4_ftrc(g_screenWidth);
    Menu_SetPerspective(0, 0, screen_width, screen_height, 4000);

    Vec3_SetAll(&orbit_target, 0.0f);
    Camera_SetOrbit(&orbit_target, 0, 0x7fff, 0, 600.0f);

    /* The model's pose buffer pointer is a word of the anim ctrl (LibAnimCtrl offset 0x44, not a named field). */
    pose_buf_addr = *(u32 *)((u8 *)g_menuExtraModel.ctrl + 0x44);
    pose_buf = (LibAnimPoseBuf *)(uintptr_t)pose_buf_addr;
    MeshNode_DrawShared(&g_menuExtraModel.node.node, LIB_ANIM_POSE_BUF_JOINTS(pose_buf));
}
