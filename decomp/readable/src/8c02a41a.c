#include "game.h"

/* Draws the main menu: the background gradient, the camera and the light, then each menu item. When the selected
 * button changes, the new item's animation starts and the menu angle turns toward the new item. */
void Menu_DrawMainMenu(void)
{
    LibAnimCtrl *ctrl;
    Vec3 look_at;
    s32 button_limit;
    s32 index;
    void *anim;
    RigidBody *body;
    const char *text;
    f32 cos_value;
    f32 scaled_angle;

    g_levelSelectHint = 0u;
    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
    Menu_SetPerspective(40, 40, 560, 400, 4000);
    Vec3_SetAll(&look_at, 0.0f);
    Camera_SetOrbit(&look_at, 4000, 0x8000, 0, 600.0f);
    Menu_SetupLight(0x5555);

    ctrl = (LibAnimCtrl *)g_mainMenuCtrl;

    if (g_overlaySelectedButton != g_mainMenuLast) {
        button_limit = 8;
        if ((g_progressMask & 0x100u) == 0u) {
            if (g_overlaySelectedButton == button_limit) {
                if (g_mainMenuLast == 0) {
                    g_overlaySelectedButton -= 1;
                } else {
                    g_overlaySelectedButton = 0;
                    g_mainMenuLast = button_limit - 1;
                }
            }
            button_limit -= 1;
        }

        if (g_mainMenuLast >= 0) {
            g_mainMenuAngle = g_menuItems[g_mainMenuLast + 1].angle + g_mainMenuAngle
                - g_menuItems[g_overlaySelectedButton + 1].angle;
            if (g_mainMenuLast == 0 && g_overlaySelectedButton == button_limit) {
                if (g_mainMenuAngle > 0) {
                    g_mainMenuAngle -= 0xffff;
                }
            } else if (g_mainMenuLast < g_overlaySelectedButton
                       || (g_overlaySelectedButton == 0 && g_mainMenuLast == button_limit)) {
                g_mainMenuAngle = (u16)g_mainMenuAngle;
            }
        }

        g_mainMenuLast = g_overlaySelectedButton;
        anim = g_menuItems[g_overlaySelectedButton + 1].anim;
        if (anim != 0) {
            body = g_menuItems[g_overlaySelectedButton + 1].body;
            if (body != 0) {
                Menu_StartAnim((MeshNode *)body, (LibAnimCtrl *)g_mainMenuCtrl, anim, g_gameTime);
            }
        }
    }

    for (index = 0; index < MENU_ITEM_COUNT; index++) {
        body = g_menuItems[index].body;
        if (body == 0) {
            continue;
        }
        Mat3_SetRotY(&body->xform.rot, g_menuItems[g_overlaySelectedButton + 1].angle + g_mainMenuAngle);
        if (index == 0 || g_overlaySelectedButton != index - 1) {
            MeshNode_DrawShared((MeshNode *)body, 0);
            continue;
        }

        /* The selected item: its text is highlighted, and a material override flashes it when it has no animation
         * or its progress bit is not set. */
        Font_Select(g_overlayFont, 1.0f, 0.0f, 0.0f);
        if ((g_progressMask & (1u << (index - 1))) != 0u && g_menuItems[index].anim != 0) {
            text = g_textStrings[g_menuItems[index].text_id];
            Anim_Advance((MeshNode *)body, g_gameTime);
            MeshNode_DrawShared((MeshNode *)body, (JointPose *)ctrl->out->poses);
        } else {
            Mem_Zero(&g_sequenceFlashMaterial, 0x34u);
            g_sequenceFlashMaterial.flags = MATERIAL_COLOR0 | MATERIAL_COLOR1 | MATERIAL_VALUE30;
            Vec3_SetXyz((Vec3 *)&g_sequenceFlashMaterial.color0, 0.5f, 0.0f, 0.0f);
            Vec3_SetXyz((Vec3 *)&g_sequenceFlashMaterial.color1, 0.7f, 0.0f, 0.0f);
            g_materialOverride = &g_sequenceFlashMaterial;
            cos_value = Math_Cos((s32)(100u * g_gameTime));
            g_materialOverrideWeight = sh4_fmac(0.35f, cos_value, 0.35f);
            MeshNode_DrawShared((MeshNode *)body, 0);
            g_materialOverride = 0;
            text = g_textStrings[426];
        }
        Menu_DrawShadowText(text, 0, 1u, TEXTBOX_COLOR_DEFAULT, 0xffff6600u, 1, 1.0f,
                            g_screenWidth * 0.5f, g_screenHeight - 120.0f, 0.98999995f);
    }

    scaled_angle = (f32)g_mainMenuAngle * 0.97999996f;
    g_mainMenuAngle = (s32)sh4_ftrc(scaled_angle);
}
