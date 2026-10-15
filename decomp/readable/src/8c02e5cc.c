#include "game.h"

/* Colour of a result row: the default colour, or the highlight colour for the row the level result is about. */
static u32 result_row_color(s32 row)
{
    if (g_levelResultMode != 0) {
        return TEXTBOX_COLOR_DEFAULT;
    }
    if (g_levelResultHighlight >= 0 && g_levelResultHighlight == row) {
        return 0xffff6600u;
    }
    return TEXTBOX_COLOR_DEFAULT;
}

/* Draws the level result screen: the title, the camera, the light and the gradient, then the five rows for the
 * level (name, best time) and the time of the level's first record. */
void Menu_DrawLevelResult(void)
{
    MenuIconNode *icon = &g_menuResultNode;
    LevelRecord *record;
    char line[32];
    s32 index;
    s32 row;
    s32 screen_height;
    u32 minutes;
    u32 seconds;
    u32 centiseconds;
    u32 color;
    f32 y;

    Menu_DrawShadowText(g_textStrings[439], 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 0,
                        1.0f, 320.0f, 40.0f, 0.99899995f);

    Menu_SetupLight(0x2aaa);

    screen_height = sh4_ftrc(g_screenHeight);
    Menu_SetPerspective(0, 200, 250, screen_height - 200, 4000);
    Mat3_SetRotY(&icon->node.xform.rot, (s32)(20u * g_gameTime));
    Camera_SetOrbit(&icon->node.xform.pos, 4000, 0, 0, 35.0f);
    MeshNode_DrawShared(&icon->node, NULL);

    screen_height = sh4_ftrc(g_screenHeight);
    Menu_SetPerspective(400, 200, 250, screen_height - 200, 4000);
    Camera_SetOrbit(&icon->node.xform.pos, 4000, 8000, 0, 35.0f);
    MeshNode_DrawShared(&icon->node, NULL);

    if (g_levelResultMode != 0) {
        Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
        if (g_levelResultMode > 1) {
            index = g_gameValue6 * 8 + g_gameValue7 - 1;
        } else {
            index = g_menuRecordGroup * 8 + g_overlaySelectedButton;
        }
    } else {
        index = g_sceneGroup * 8 + g_sceneNumber - 1;
    }

    /* the row index must be a level record: 0..RECORD_COUNT - 1 */
    if (index < 0 || index >= RECORD_COUNT) {
        return;
    }

    record = &g_levelRecords[index];
    Menu_DrawShadowText(g_textStrings[record->value_00], 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                        0.79999995f, 320.0f, 100.0f, 0.98999995f);

    for (row = 0; row < 5; row++) {
        color = result_row_color(row);
        y = (f32)(50 * row) + 150.0f;

        sprintf(line, g_strIntFmt, row + 1, color);
        Menu_DrawShadowText(line, 0, 0, color, TEXTBOX_COLOR_SHADOW, 1,
                            0.7f, 200.0f, y, 0.98999995f);

        Menu_DrawShadowText(record->names[row], 0, 0, color, TEXTBOX_COLOR_SHADOW, 1,
                            0.7f, 240.0f, y, 0.98999995f);

        Time_SplitMs((u32)record->times[row], &minutes, &seconds, &centiseconds);
        sprintf(line, g_strResultTimeFmt, minutes, seconds, centiseconds);
        Menu_DrawShadowText(line, 0, 0, color, TEXTBOX_COLOR_SHADOW, 1,
                            0.7f, 350.0f, y, 0.98999995f);
    }

    /* the loop leaves row at 5: the line below the rows */
    record = &g_levelRecords[index];
    if (record->unknown_20 == 0) {
        return;
    }
    Time_SplitMs(record->unknown_20, &minutes, &seconds, &centiseconds);
    sprintf(line, g_strResultNamedTimeFmt, g_textStrings[97], minutes, seconds, centiseconds);
    y = (f32)(50 * row) + 150.0f;
    Menu_DrawShadowText(line, 0, 1, 0xffff6600u, TEXTBOX_COLOR_SHADOW, 1,
                        0.7f, 320.0f, y, 0.98999995f);
}
