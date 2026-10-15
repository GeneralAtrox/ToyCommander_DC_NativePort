#include "game.h"

/* Colour and line scale of the marker for margin index. The selected margin pulses with the game clock and is
 * drawn thicker; the others are fixed. */
static void margin_marker(u32 *colour, f32 *scale, s32 index)
{
    f32 wave;
    s32 level;

    if (g_overlaySelectedButton != index) {
        *colour = 0xff4040ffu;
        *scale = 1.0f;
        return;
    }
    wave = Math_Cos((s32)(g_gameTime * 60u));
    level = sh4_ftrc(wave * 128.0f);
    *colour = ((u32)(u8)(level + 128) << 16) | 0xff0020ffu;
    *scale = 3.0f;
}

/* Line width for an edge: half the marker scale, but never below half of 1.0. */
static void set_edge_line_width(f32 scale)
{
    if (scale < 1.0f) {
        scale = 1.0f;
    }
    g_lineWidth = scale * 0.5f;
}

/* Draws the screen margin editor: a gradient, one slider per margin, and the rectangle the margins enclose
 * (the edge of the selected margin is highlighted). */
void Hud_DrawMarginEditor(void)
{
    s32 *margins = g_screenMarginsEdit;
    const f32 slider_y[4] = { 120.0f, 170.0f, 270.0f, 320.0f };
    u32 colours[4];
    f32 scales[4];
    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
    s32 i;

    Menu_DrawGradient(0xffb9bcdcu, 0xff1031c9u, 0xff04192eu, 150.0f);
    for (i = 0; i < 4; i++) {
        Menu_DrawSlider(&margins[i], 50, i, 400.0f, 600.0f, slider_y[i], 0.7f);
    }
    PvrHeader_Submit(&g_pvrHeaders[4]);
    g_spriteDepthNoAlpha = 0.8997999f;

    for (i = 0; i < 4; i++) {
        margin_marker(&colours[i], &scales[i], i);
    }

    left = (f32)margins[0];
    top = (f32)margins[1];
    right = (g_screenWidth - (f32)margins[2]) - 1.0f;
    bottom = (g_screenHeight - (f32)margins[3]) - 1.0f;

    set_edge_line_width(scales[0]);
    Draw_Line2D(colours[0], left, top, left, bottom);
    set_edge_line_width(scales[1]);
    Draw_Line2D(colours[1], left, top, right, top);
    set_edge_line_width(scales[2]);
    Draw_Line2D(colours[2], right, top, right, bottom);
    set_edge_line_width(scales[3]);
    Draw_Line2D(colours[3], left, bottom, right, bottom);

    g_lineWidth = 0.5f;
    g_spriteDepthNoAlpha = 0.9999999f;
    Hud_DrawMarginPreview();
}
