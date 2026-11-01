#include "game.h"

/* VMU select screen: draws the eight VMU slots (2 rows x 4 drives). When any slot
 * is present, draws the two socket panels and their port labels; otherwise shows
 * the "no VMU" message box. */
void Menu_DrawVmuSelect(void)
{
    s32 found = 0;
    s32 drive;
    u32 panel = 0x7fffffffu;
    u32 color = TEXTBOX_COLOR_SHADOW;
    u32 shadow = 0xff000000u;

    Menu_DrawBackdrop();
    Menu_SetupLight(0x2aaa);

    for (drive = 0; drive < 8; drive++) {
        /* two slots per socket panel */
        s32 x = 65 + (drive & 1) * 110 + ((drive >> 1) & 1) * 300;
        s32 y = (drive < 4) ? 0x5a : 0x122;
        s32 angle = (drive & 1) ? 3000 : -3000;
        found += Menu_DrawVmuSlot(x, y, angle, drive);
    }

    Draw_BeginFlatAlpha();

    if (found != 0) {
        Overlay_ClearTextsFlag();
        Draw_FlatRect(panel, 40.0f, 100.0f, 300.0f, 170.0f, 1e-4f);
        Draw_FlatRect(panel, 340.0f, 100.0f, 600.0f, 170.0f, 1e-4f);
        Draw_FlatRect(panel, 40.0f, 300.0f, 300.0f, 370.0f, 1e-4f);
        Draw_FlatRect(panel, 340.0f, 300.0f, 600.0f, 370.0f, 1e-4f);

        Menu_DrawShadowText(g_strVmuSocket1, 0, 0, color, shadow, 0, 0.599999964f, 45.0f, 150.0f, 2e-4f);
        Menu_DrawShadowText(g_strVmuSocket2, 0, 4, color, shadow, 0, 0.599999964f, 295.0f, 150.0f, 2e-4f);
        Menu_DrawShadowText(g_strVmuSocket1, 0, 0, color, shadow, 0, 0.599999964f, 345.0f, 150.0f, 2e-4f);
        Menu_DrawShadowText(g_strVmuSocket2, 0, 4, color, shadow, 0, 0.599999964f, 595.0f, 150.0f, 2e-4f);
        Menu_DrawShadowText(g_strVmuSocket1, 0, 0, color, shadow, 0, 0.599999964f, 45.0f, 350.0f, 2e-4f);
        Menu_DrawShadowText(g_strVmuSocket2, 0, 4, color, shadow, 0, 0.599999964f, 295.0f, 350.0f, 2e-4f);
        Menu_DrawShadowText(g_strVmuSocket1, 0, 0, color, shadow, 0, 0.599999964f, 345.0f, 350.0f, 2e-4f);
        Menu_DrawShadowText(g_strVmuSocket2, 0, 4, color, shadow, 0, 0.599999964f, 595.0f, 350.0f, 2e-4f);
        return;
    }

    Draw_FlatRect(panel, 40.0f, 100.0f, 600.0f, 370.0f, 0.96999997f);
    TextBox_Layout(g_textStrings[0x1be], 80.0f, 130.0f, 560.0f, 340.0f, 1.0f);
}
