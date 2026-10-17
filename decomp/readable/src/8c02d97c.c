#include "game.h"

/* Draws the slot's 2D body: lights and frames it with a camera, then draws it with the menu sequence's blended
 * pose. Does nothing while the slot has no body. */
void Menu_DrawSlotBody(void)
{
    LightBlock light_block;
    Light *light;
    Transform xf;
    Vec3 color;
    Vec3 target;
    LibAnimCtrl *seq;
    s32 width;
    s32 height;

    if (g_menuSlotBody2D == NULL) {
        return;
    }

    Menu_ClearLights();

    Mat3_FromEuler(&xf.rot, 0, 0, 0);
    Vec3_SetAll(&xf.pos, 0.0f);
    xf.pos.z = 1000.0f;

    Vec3_SetAll(&color, 1.0f);
    light = (Light *)&light_block;
    Light_Init(light, &xf, LIGHT_ON | 0x4u, (ColorRgbF *)&color, 800.0f, 1500.0f, 1.0f, 1.0f);
    Light_AddToList(light);

    width = (s32)sh4_ftrc(g_screenWidth);
    height = (s32)sh4_ftrc(g_screenHeight);
    Menu_SetPerspective(0, 0, width, height, 4000);

    Vec3_SetAll(&target, 0.0f);
    Camera_SetOrbit(&target, 0, 0x7fff, 0, 1000.0f);

    seq = (LibAnimCtrl *)g_menuSeqCtrl;
    MeshNode_DrawShared((MeshNode *)g_menuSlotBody2D, LIB_ANIM_POSE_BUF_JOINTS(seq->out));
}
