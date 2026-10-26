#include "game.h"

/* Draws a slider spanning x_a..x_b at height y: the panel with a cap at each end, and a knob placed by
 * *value within range. When this slider's button is the selected one, the menu keeps its value and range. */
void Menu_DrawSlider(s32 *value, s32 range, s32 button, f32 x_a, f32 x_b, f32 y, f32 size)
{
    f32 x_max = x_a > x_b ? x_a : x_b;
    f32 x_min = x_b > x_a ? x_a : x_b;
    f32 cap = floorf(sh4_fmac(32.0f, size, 0.5f));
    f32 knob_w;
    f32 knob_x;
    f32 knob_inset;
    f32 bar_left;
    f32 bar_right;
    f32 bar_top;
    f32 bar_bottom;

    Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, 0,
                    x_max, y, x_max - cap, y + cap, 0.10003f);
    Menu_DrawSprite(&g_menuPanelSprite, g_menuPanelSprite.texture, 0xffffffffu, 0,
                    x_min, y, x_min + cap, y + cap, 0.10003f);
    x_max = x_max - cap;
    x_min = x_min + cap;

    if (range == 0) {
        return;
    }

    knob_w = floorf(sh4_fmac(16.0f, size, 0.5f));
    knob_x = x_min + (x_max - x_min - knob_w) * (f32)*value / (f32)range - 1.0f;

    knob_inset = floorf(sh4_fmac(10.0f, size, 0.5f));
    Menu_DrawSprite(&g_menuSliderSprite, g_menuSliderSprite.texture, 0xffffffffu, 0,
                    knob_x - knob_inset, y, knob_x + cap, y + cap, 0.10002f);

    Draw_BeginFlatAlpha();
    bar_bottom = floorf(y + cap - 3.5f);
    bar_right = floorf(knob_x + 0.5f);
    bar_top = floorf(y + 4.5f);
    bar_left = floorf(x_min + 0.5f);
    Draw_FlatRect(0xafff6600u, bar_left, bar_top, bar_right, bar_bottom, 0.10002f);

    if (g_overlaySelectedButton == button) {
        g_menuSliderRange = range;
        g_menuSliderValue = value;
        g_menuFlags |= 0x2000u;
    }
}
