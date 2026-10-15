#include "game.h"

/* Draws a level time as "label m:ss.cc" above the entry, in the selected entry's shadow colour. */
static void Menu_DrawLevelTime(u32 ms, const char *label, u32 align, f32 x, u32 shadow_color)
{
    u32 minutes;
    u32 seconds;
    u32 centis;
    char text[0x80];

    Time_SplitMs(ms, &minutes, &seconds, &centis);
    sprintf(text, g_strLevelRecordFmt, label, minutes, seconds, centis);
    Menu_DrawShadowText(text, 0, align, TEXTBOX_COLOR_DEFAULT, shadow_color, 1, 0.7f, x, 40.0f, 0.98999995f);
}

/* Draws one entry of the level select: the entry's mesh turns with the wheel, and its textured groups show the
 * level's icon (the placeholder texture when state is 0). The selected entry also draws its title, its best and
 * par times, and the preview camera. */
void Menu_DrawLevelEntry(s32 group, s32 index, MeshNode *node, s32 state)
{
    const u32 selected_shadow = 0xffff6600u;
    const s32 has_second_body = state > 2 || (index == 7 && state > 1);
    MeshIter iter;
    LevelRecord *record;
    MeshGroup *mesh_group;
    RigidBody *menu_body;
    MeshNode *marker;
    Vec3 *marker_pos;
    const char *title;
    s32 record_index;
    s32 from_selected;
    s32 wheel_div;
    s32 angle;

    record_index = group * 8 + index - 1;
    record = &g_levelRecords[record_index];
    marker = &g_menuMarkerNode.node.node;
    marker_pos = &marker->xform.pos;

    MeshIter_Init(&iter, node->mesh);
    if (iter.polys_left != 0) {
        do {
            mesh_group = iter.group;
            if ((mesh_group->flags & MESH_GROUP_UV) != 0) {
                if (state == 0) {
                    mesh_group->texture = g_levelPlaceholderTexture;
                } else {
                    mesh_group->texture = record->icon;
                }
            }
        } while (MeshIter_NextGroup(&iter, (MeshPolyFn)Menu_NoPolyFn) != 0);
    }

    from_selected = index - g_overlaySelectedButton - 1;
    wheel_div = Shc_DivS32(7, (s32)((u32)from_selected * 65535u));
    angle = (s32)((u32)g_levelWheelAngle - (u32)wheel_div + 0xfe8du);
    g_levelWheelAngle = (s32)sh4_ftrc((f32)g_levelWheelAngle * 0.97999996f);
    Mat3_SetRotY(&node->xform.rot, angle);

    if (index - 1 == g_overlaySelectedButton) {
        MeshNode_DrawShared(node, ANIM_CTRL_POSES(g_levelSelectCtrl));
        if (has_second_body) {
            menu_body = g_menuBodies[2];
            Mat3_SetRotY(&menu_body->xform.rot, angle);
            MeshNode_DrawShared((MeshNode *)menu_body, ANIM_CTRL_POSES(g_levelSelectCtrl));
        }

        Font_Select(g_overlayFont, 1.0f, 0.0f, 0.0f);
        if (state == 0) {
            title = g_textStrings[426];
        } else {
            title = g_textStrings[record->value_00];
        }
        Menu_DrawShadowText(title, 0, 1, TEXTBOX_COLOR_DEFAULT, selected_shadow, 1, 1.0f, 240.0f, 355.0f, 0.98999995f);

        if (state != 0) {
            if (record->unknown_20 != 0) {
                Menu_DrawLevelTime(record->unknown_20, g_textStrings[97], 0, 40.0f, selected_shadow);
            }
            if (record->par_time != 0) {
                Menu_DrawLevelTime((u32)record->par_time, g_textStrings[427], 4, 600.0f, selected_shadow);
            }

            Menu_SetPerspective(30, 370, 100, 90, 4000);
            Vec3_SetAll(marker_pos, 0.0f);
            Camera_SetOrbit(marker_pos, 10000, 0x7fff, 0, 40.0f);
            Anim_Advance(marker, g_gameTime);
            MeshNode_DrawShared(marker, ANIM_CTRL_POSES(g_menuMarkerNode.ctrl));
            Menu_DrawShadowText(g_textStrings[439], 0, 0, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1, 0.5f, 100.0f, 420.0f, 0.98999995f);

            Menu_SetPerspective(40, 80, 400, 400, 4000);
            Camera_SetOrbit(&node->xform.pos, 4000, 0x8000, 0, 450.0f);
        }
    } else {
        MeshNode_DrawShared(node, NULL);
        if (has_second_body) {
            menu_body = g_menuBodies[2];
            Mat3_SetRotY(&menu_body->xform.rot, angle);
            MeshNode_DrawShared((MeshNode *)menu_body, NULL);
        }
    }
}
