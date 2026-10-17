#include "game.h"

/* One row of four VMU slots. Returns how many of them have a usable card. */
static s32 DrawVmuRow(s32 y, s32 first_drive)
{
    s32 ready_count = 0;

    ready_count += Menu_DrawVmuSlot(65, y, -3000, first_drive);
    ready_count += Menu_DrawVmuSlot(175, y, 3000, first_drive + 1);
    ready_count += Menu_DrawVmuSlot(365, y, -3000, first_drive + 2);
    ready_count += Menu_DrawVmuSlot(475, y, 3000, first_drive + 3);
    return ready_count;
}

static void DrawVmuPanel(f32 x0, f32 y0, f32 x1, f32 y1)
{
    Draw_FlatRect(0x7fffffffu, x0, y0, x1, y1, 1e-4f);
}

/* Socket caption: shadowed text in the shared colour, at a fixed scale and depth. */
static void DrawVmuLabel(const char *text, u32 align, f32 x, f32 y)
{
    Menu_DrawShadowText(text, 0, align, TEXTBOX_COLOR_SHADOW, 0xff000000u, 0,
                        0.599999964f, x, y, 2e-4f);
}

void Menu_DrawVmuSelect(void)
{
    s32 ready_count = 0;

    Menu_DrawBackdrop();
    Menu_SetupLight(0x2aaa);

    ready_count += DrawVmuRow(90, 0);
    ready_count += DrawVmuRow(290, 4);

    Draw_BeginFlatAlpha();
    if (ready_count != 0) {
        Overlay_ClearTextsFlag();
        DrawVmuPanel(40.0f, 100.0f, 300.0f, 170.0f);
        DrawVmuPanel(340.0f, 100.0f, 600.0f, 170.0f);
        DrawVmuPanel(40.0f, 300.0f, 300.0f, 370.0f);
        DrawVmuPanel(340.0f, 300.0f, 600.0f, 370.0f);

        DrawVmuLabel(g_strVmuSocket1, 0, 45.0f, 150.0f);
        DrawVmuLabel(g_strVmuSocket2, 4, 295.0f, 150.0f);
        DrawVmuLabel(g_strVmuSocket1, 0, 345.0f, 150.0f);
        DrawVmuLabel(g_strVmuSocket2, 4, 595.0f, 150.0f);
        DrawVmuLabel(g_strVmuSocket1, 0, 45.0f, 350.0f);
        DrawVmuLabel(g_strVmuSocket2, 4, 295.0f, 350.0f);
        DrawVmuLabel(g_strVmuSocket1, 0, 345.0f, 350.0f);
        DrawVmuLabel(g_strVmuSocket2, 4, 595.0f, 350.0f);
        return;
    }

    /* No card at all: a single message box over the screen. */
    Draw_FlatRect(0x7fffffffu, 40.0f, 100.0f, 600.0f, 370.0f, 0.97f);
    TextBox_Layout(g_textStrings[446], 80.0f, 130.0f, 560.0f, 340.0f, 1.0f);
}
