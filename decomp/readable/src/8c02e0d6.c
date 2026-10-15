#include "game.h"

/* Draws the selected level's name and description, and its par time when it has one. */
void Menu_DrawLevelInfo(void)
{
    OverlaySprite *panel = &g_menuPanelSprite;
    s32 index;
    s32 group;
    s32 number;
    s32 quotient;
    s32 text_id;
    s32 desc_id;
    s32 par_time;
    u32 record_index;
    u32 minutes;
    u32 seconds;
    u32 centis;
    char text[24];

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
    Menu_DrawSprite(panel, panel->texture, 0xffffffffu, 0, 30.0f, 30.0f, 90.0f, 90.0f, 0.98999995f);
    Menu_DrawSprite(panel, panel->texture, 0xffffffffu, 0, 610.0f, 30.0f, 550.0f, 90.0f, 0.98999995f);

    index = g_viewerListIndex;
    if (g_menuSliderRange == g_viewerListCount) {
        group = g_viewerListEntries[index].group;
        number = g_viewerListEntries[index].number;
    } else {
        /* The list has 7 levels per group. */
        quotient = Shc_DivS32(7, index);
        group = quotient + 1;
        number = index - quotient * 7 + 1;
    }

    text_id = Level_GetTextId(group, number);
    Menu_DrawShadowText(g_textStrings[text_id], 0, 1, TEXTBOX_COLOR_DEFAULT, TEXTBOX_COLOR_SHADOW, 1,
                        0.79999995f, 340.0f, 40.0f, 0.98999995f);

    desc_id = Level_GetDescTextId(group, number);
    TextScroll_Layout(g_textStrings[desc_id], 0, 240.0f, 100.0f, 610.0f, 395.0f, 0.7f);

    record_index = (u32)group * 8u + (u32)number - 1u;
    par_time = g_levelRecords[record_index].par_time;
    if (par_time != 0) {
        Menu_DrawShadowText(g_textStrings[(u32)group * 8u + 0x1cu], 0, 1, 0xffff6600u, TEXTBOX_COLOR_SHADOW, 1,
                            0.79999995f, 125.0f, 365.0f, 0.98999995f);

        Time_SplitMs((u32)par_time, &minutes, &seconds, &centis);

        /* The raw call leaves the out-pointers in r5..r7, and the format word and the three values on the stack. */
        sprintf(text, (const char *)&minutes, (u32)(uintptr_t)&seconds, (u32)(uintptr_t)&centis,
                0u, minutes, seconds, centis);

        Menu_DrawShadowText(text, 0, 1, 0xffff6600u, TEXTBOX_COLOR_SHADOW, 1,
                            0.79999995f, 125.0f, 395.0f, 0.98999995f);
    }

    Overlay_ClearTextsFlag();
}
