#include "game.h"

/* Draws the VMU file list: up to seven rows of file names scrolled so the selected file is in view, then the
 * menu panel and the marker node, unless the selected file was drawn as the player's own file. */
void Menu_DrawVmuFileList(void)
{
    s32 scroll = 0;
    s32 i;
    s32 row;
    s32 name_offset;
    s32 found = 0;
    f32 y;

    Menu_DrawBackdrop();
    Draw_BeginFlatAlpha();
    Draw_FlatRect(0x7fffffffu, 100.0f, 100.0f, 540.0f, 370.0f, 0.0001f);

    if (g_vmuFileIndex >= 7) {
        scroll = g_vmuFileIndex - 6;
    }

    /* At most seven rows, and never more than there are files (the count is read each row). */
    for (i = 0; i <= 6 && i <= g_vmuFileCount; i++) {
        row = scroll + i;

        name_offset = 0;
        if (Str_CompareEntry(g_vmuFileNames[row], g_textStrings[449]) != 0) {
            name_offset = VMU_FILE_PREFIX_LEN;
        }
        y = sh4_fmac(32.0f, (f32)i, 120.0f);

        if (row == g_vmuFileIndex) {
            Menu_DrawShadowText(g_vmuFileNames[row] + name_offset, 0, 1, 0xffff6600u, TEXTBOX_COLOR_SHADOW,
                                1, 1.0f, 320.0f, y, 0.98999995f);
            if (Str_CompareEntry(g_vmuFileNames[row], g_textStrings[449]) == 0) {
                found = 1;
            } else if (Str_CompareEntry(g_vmuPlayerName, g_vmuFileNames[g_vmuFileIndex] + VMU_FILE_PREFIX_LEN) == 0 &&
                       g_vmuSelectedDrive == g_vmuPlayerDrive) {
                found = 1;
            }
        } else {
            Menu_DrawShadowText(g_vmuFileNames[row] + name_offset, 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                                1, 1.0f, 320.0f, y, 0.98999995f);
        }
    }

    if (g_vmuFileCount > 0) {
        Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, -16383,
                        150.0f, 120.0f, 180.0f, 150.0f, 0.98999995f);
        Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, 16383,
                        120.0f, 340.0f, 150.0f, 370.0f, 0.98999995f);
    }

    if (found) {
        return;
    }

    Menu_SetPerspective(30, 370, 100, 90, 4000);
    Vec3_SetAll(&g_menuMarkerNode.node.node.xform.pos, 0.0f);
    Camera_SetOrbit(&g_menuMarkerNode.node.node.xform.pos, 10000, 0x7fff, 0, 40.0f);
    Anim_Advance(&g_menuMarkerNode.node.node, g_gameTime);
    Menu_SetupLight(0x5555);
    /* MenuCtrlNode word 0x90 (not declared in s07.h): the joint poses of the marker, at +8. */
    MeshNode_DrawShared(&g_menuMarkerNode.node.node,
                        (JointPose *)(uintptr_t)(*(u32 *)((u8 *)&g_menuMarkerNode + 0x90) + 8u));
    Menu_DrawShadowText(g_textStrings[448], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW,
                        1, 0.5f, 100.0f, 420.0f, 0.98999995f);
}
