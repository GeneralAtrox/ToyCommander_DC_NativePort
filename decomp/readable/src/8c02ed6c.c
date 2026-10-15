#include "game.h"

/* Draws the record time of a level under the viewer: its title, then its par time. */
static void Menu_DrawRecordTime(s32 group, s32 record_index)
{
    const LevelRecord *record = &g_levelRecords[record_index];
    char time_text[16];
    u32 minutes;
    u32 seconds;
    u32 centis;

    if (record->par_time == 0) {
        return;
    }
    Menu_DrawShadowText(g_textStrings[group * 8 + 28], 0, 1, TEXTBOX_COLOR_HIGHLIGHT,
                        TEXTBOX_COLOR_SHADOW, 1, 0.79999995f, 125.0f, 365.0f, 0.98999995f);
    Time_SplitMs((u32)record->par_time, &minutes, &seconds, &centis);
    /* The original passes the minutes slot's address in the second register and the format and the
     * three values in the stack words; the declared two-argument sprintf takes only the first two. */
    sprintf(time_text, (const char *)&minutes);
    Menu_DrawShadowText(time_text, 0, 1, TEXTBOX_COLOR_HIGHLIGHT, TEXTBOX_COLOR_SHADOW, 1,
                        0.79999995f, 125.0f, 395.0f, 0.98999995f);
}

/* Draws the slot viewer: the scrolling text panel and the marker model when the scroll redraws, the record
 * time of the level shown, and the slot's body with its animation (and the light and camera for it). */
void Menu_DrawSlotViewer(s32 slot, s32 anim)
{
    Transform light_xf;
    ColorRgbF light_color;
    Light light;
    Vec3 orbit_target;
    RigidBody *body;
    f32 clip_height;
    s32 screen_lines;

    if (slot < 0 || slot > 7) {
        return;
    }

    if (g_textScrollRedraw != 0) {
        g_textScrollRedraw = 0;
        TextScroll_Draw(&g_textScrollPos);

        clip_height = g_textScrollClip.y1 - g_textScrollClip.y0;
        if (g_textScrollHeight > clip_height) {
            Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, -16383,
                            230.0f, 100.0f, 250.0f, 120.0f, 0.98999995f);
            Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, 0x3fff,
                            210.0f, 400.0f, 230.0f, 420.0f, 0.98999995f);
        }

        if (g_menuDrawMarkerNode != 0) {
            MeshNode *marker = &g_menuMarkerNode.node.node;

            Menu_SetPerspective(200, 370, 100, 90, 4000);
            Vec3_SetAll(&marker->xform.pos, 0.0f);
            Camera_SetOrbit(&marker->xform.pos, 10000, 0x7fff, 0, 40.0f);
            Anim_Advance(marker, g_gameTime);
            Menu_SetupLight(0x5555);
            MeshNode_DrawShared(marker, ANIM_CTRL_POSES(g_menuMarkerNode.ctrl));
            Menu_DrawShadowText(g_textStrings[439], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                                0.5f, 260.0f, 420.0f, 0.98999995f);
        }
    }

    if (g_menuViewerShowRecord != 0 && slot < 7) {
        /* GAME_FLAG_CHEAT_08 is 0x08 here: a scene is running, so the record is the scene's level. */
        if ((g_menuFlags & MENU_FLAG_VIEWER_LIST) == 0) {
            if (g_gameFlags & GAME_FLAG_CHEAT_08) {
                Menu_DrawRecordTime(g_sceneGroup, g_sceneGroup * 8 + g_sceneNumber - 1);
            } else {
                Menu_DrawRecordTime(g_menuRecordGroup, g_menuRecordGroup * 8 + g_menuRecordIndex);
            }
        }
        g_menuViewerShowRecord = 0;
    }

    body = g_menuSlotBodies[slot];
    if (body == NULL) {
        return;
    }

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
    light_xf.pos.y = 700.0f;
    light_xf.pos.z = 1000.0f;
    Vec3_SetAll((Vec3 *)&light_color, 1.0f);
    Light_Init(&light, &light_xf, LIGHT_ON | 0x4u, &light_color, 800.0f, 1500.0f, 1.0f, 1.0f);
    Light_AddToList(&light);

    screen_lines = sh4_ftrc(g_screenHeight);
    Menu_SetPerspective(0, 100, 250, screen_lines - 200, 4000);

    Vec3_SetAll(&orbit_target, 0.0f);
    orbit_target.y = (f32)g_menuSlotViewHeight[slot];
    Camera_SetOrbit(&orbit_target, 0xfff, 0x6c77, 0, (f32)g_menuSlotViewDistance[slot]);

    if (g_menuSlotAnims[slot][anim] != NULL) {
        MeshNode_DrawShared((MeshNode *)body, ANIM_CTRL_POSES(g_menuSlotCtrl));
    } else {
        MeshNode_DrawShared((MeshNode *)body, NULL);
    }
}
