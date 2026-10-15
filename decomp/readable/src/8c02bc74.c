#include "game.h"

/* The VMU select screen: the backdrop, a grid of memory card slots (two rows of four), a flat panel behind
 * each socket caption. With no usable drive drawn, a single message replaces the panel. */
void Menu_DrawVmuSelect(void)
{
    const s32 slot_x[4] = {65, 175, 365, 475};
    const s32 slot_y[2] = {90, 290};
    const s32 slot_angle[2] = {-3000, 3000};
    const f32 panel_x0[2] = {40.0f, 340.0f};
    const f32 panel_x1[2] = {300.0f, 600.0f};
    const f32 panel_y0[2] = {100.0f, 300.0f};
    const f32 panel_y1[2] = {170.0f, 370.0f};
    const f32 caption_x[4] = {45.0f, 295.0f, 345.0f, 595.0f};
    const f32 caption_y[2] = {150.0f, 350.0f};
    u32 drawn = 0;
    s32 drive;
    s32 row;
    s32 col;

    Menu_DrawBackdrop();
    Menu_SetupLight(0x2aaa);

    for (drive = 0; drive < VMU_DRIVE_COUNT; drive++) {
        col = drive & 3;
        row = drive >> 2;
        drawn += (u32)Menu_DrawVmuSlot(slot_x[col], slot_y[row], slot_angle[drive & 1], drive);
    }

    Draw_BeginFlatAlpha();
    if (drawn == 0u) {
        Draw_FlatRect(0x7fffffffu, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        TextBox_Layout(g_textStrings[446], 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        return;
    }

    Overlay_ClearTextsFlag();
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            Draw_FlatRect(0x7fffffffu, panel_x0[col], panel_y0[row], panel_x1[col], panel_y1[row], 1e-4f);
        }
    }

    for (row = 0; row < 2; row++) {
        for (col = 0; col < 4; col++) {
            const char *text = (col & 1) ? g_strVmuSocket2 : g_strVmuSocket1;
            u32 align = (col & 1) ? 4u : 0u;

            Menu_DrawShadowText(text, 0, align, TEXTBOX_COLOR_SHADOW, 0xff000000u, 0, 0.599999964f,
                                caption_x[col], caption_y[row], 2e-4f);
        }
    }
}
