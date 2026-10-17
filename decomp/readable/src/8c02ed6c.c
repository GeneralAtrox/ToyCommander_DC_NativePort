#include "game.h"

/* Draws a record's title, then its time as "min:sec.centis" under it, in the slot viewer. */
static void Menu_DrawRecordTime(const char *title, s32 par_time)
{
    char text[32];
    u32 min;
    u32 sec;
    u32 centis;

    Menu_DrawShadowText(title, 0, 1, TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW, 1,
                        0.79999995f, 125.0f, 365.0f, 0.98999995f);
    Time_SplitMs((u32)par_time, &min, &sec, &centis);
    sprintf(text, g_strRecordTimeFmt, min, sec, centis);
    Menu_DrawShadowText(text, 0, 1, TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW, 1,
                        0.79999995f, 125.0f, 395.0f, 0.98999995f);
}

/* Draws the menu's scrolling text and panel, the marker model, the record time of the current level or the
 * selected record, and the body of the given slot with its animation. */
void Menu_DrawSlotViewer(s32 slot, s32 anim)
{
    Transform light_xf;
    ColorRgbF light_color;
    LightBlock light_block;
    Vec3 orbit_target;
    MeshNode *marker;
    LibAnimCtrl *marker_ctrl;
    LibAnimCtrl *slot_ctrl;
    RigidBody *body;
    LevelRecord *record;
    s32 record_index;
    f32 clip_height;

    marker = &g_menuMarkerNode.node.node;
    marker_ctrl = (LibAnimCtrl *)g_menuMarkerNode.ctrl;
    slot_ctrl = (LibAnimCtrl *)g_menuSlotCtrl;

    if (slot < 0 || slot > 7) {
        return;
    }

    if (g_textScrollRedraw != 0) {
        g_textScrollRedraw = 0;
        TextScroll_Draw(&g_textScrollPos);
        clip_height = g_textScrollClip.y1 - g_textScrollClip.y0;
        if (g_textScrollHeight > clip_height) {
            Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, TEXTBOX_COLOR_WHITE, -16383,
                            230.0f, 100.0f, 250.0f, 120.0f, 0.98999995f);
            Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, TEXTBOX_COLOR_WHITE, 16383,
                            210.0f, 400.0f, 230.0f, 420.0f, 0.98999995f);
        }

        if (g_menuDrawMarkerNode != 0) {
            Menu_SetPerspective(200, 370, 100, 90, 4000);
            Vec3_SetAll(&marker->xform.pos, 0.0f);
            Camera_SetOrbit(&marker->xform.pos, 10000, 0x7fff, 0, 40.0f);
            Anim_Advance(marker, g_gameTime);
            Menu_SetupLight(0x5555);
            MeshNode_DrawShared(marker, LIB_ANIM_POSE_BUF_JOINTS(marker_ctrl->out));
            Menu_DrawShadowText(g_textStrings[439], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                                0.5f, 260.0f, 420.0f, 0.98999995f);
        }
    }

    if (g_menuViewerShowRecord != 0 && slot < 7) {
        if ((g_menuFlags & MENU_FLAG_VIEWER_LIST) == 0) {
            if ((g_gameFlags & GAME_FLAG_SCENE_RUNNING) != 0) {
                record_index = (g_sceneGroup << 3) + g_sceneNumber - 1;
                record = &g_levelRecords[record_index];
                if (record->par_time != 0) {
                    Menu_DrawRecordTime(g_textStrings[(g_sceneGroup << 3) + 28], record->par_time);
                }
            } else {
                record_index = (g_menuRecordGroup << 3) + g_menuRecordIndex;
                record = &g_levelRecords[record_index];
                if (record->par_time != 0) {
                    Menu_DrawRecordTime(g_textStrings[(g_menuRecordGroup << 3) + 28], record->par_time);
                }
            }
        }
        g_menuViewerShowRecord = 0;
    }

    body = g_menuSlotBodies[slot];
    if (body != NULL) {
        if (g_menuViewerAnimStarted != 0) {
            if (g_menuSlotAnims[slot][anim] != NULL) {
                Anim_Advance((MeshNode *)body, g_gameTime);
            }
        } else {
            Vec3_SetAll(&body->xform.pos, 0.0f);
            Mat3_SetScale(&body->xform.rot, 1.0f);
            if (g_menuSlotAnims[slot][anim] != NULL) {
                Menu_StartAnim((MeshNode *)body, (LibAnimCtrl *)g_menuSlotCtrl,
                               g_menuSlotAnims[slot][anim], g_gameTime);
            }
            g_menuViewerAnimStarted = 1;
        }

        Menu_ClearLights();

        Mat3_FromEuler(&light_xf.rot, 0, 0, 0);
        Vec3_SetAll(&light_xf.pos, 0.0f);
        light_xf.pos.z = 1000.0f;
        light_xf.pos.y = 700.0f;

        Vec3_SetAll((Vec3 *)&light_color, 1.0f);
        Light_Init((Light *)&light_block, &light_xf, LIGHT_ON | 0x4u, &light_color,
                   800.0f, 1500.0f, 1.0f, 1.0f);
        Light_AddToList((Light *)&light_block);

        Menu_SetPerspective(0, 100, 250, sh4_ftrc(g_screenHeight) - 200, 4000);

        Vec3_SetAll(&orbit_target, 0.0f);
        orbit_target.y = (f32)g_menuSlotViewHeight[slot];
        Camera_SetOrbit(&orbit_target, 0xfff, 0x6c77, 0, (f32)g_menuSlotViewDistance[slot]);

        if (g_menuSlotAnims[slot][anim] != NULL) {
            MeshNode_DrawShared((MeshNode *)body, LIB_ANIM_POSE_BUF_JOINTS(slot_ctrl->out));
        } else {
            MeshNode_DrawShared((MeshNode *)body, NULL);
        }
    }
}
