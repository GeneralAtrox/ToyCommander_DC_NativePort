#include "game.h"

/* One channel of the light edge: brighter by LIB_BEVEL_LIGHT_DELTA, clamped to 255. */
static u32 bevel_light_channel(u32 value)
{
    u32 lit = value + (u32)LIB_BEVEL_LIGHT_DELTA;

    if (lit > 255u) {
        return 255u;
    }
    return lit;
}

/* One channel of the dark edge: 50 darker, floored at 0. */
static u32 bevel_dark_channel(u32 value)
{
    if (value > 50u) {
        return value - 50u;
    }
    return 0u;
}

static u32 bevel_colour(u32 red, u32 green, u32 blue)
{
    return 0xff000000u | (red << 16) | (green << 8) | blue;
}

/* Draws an arrow-shaped bevel inside the rectangle (x0, y0)-(x1, y1), inset by one pixel.
 * The arrow points in the LIB_BEVEL_DIR_* direction given by style; LIB_BEVEL_SUNKEN swaps
 * the light and dark edges. The triangle uses argb itself, the strips the two edge colours. */
void Lib_DrawBevelArrow(u32 style, u32 argb, f32 x0, f32 y0, f32 x1, f32 y1)
{
    u32 red = (argb >> 16) & 0xffu;
    u32 green = (argb >> 8) & 0xffu;
    u32 blue = argb & 0xffu;
    u32 light = bevel_colour(bevel_light_channel(red),
                             bevel_light_channel(green),
                             bevel_light_channel(blue));
    u32 dark = bevel_colour(bevel_dark_channel(red),
                            bevel_dark_channel(green),
                            bevel_dark_channel(blue));
    u32 colour_a;
    u32 colour_b;

    f32 left = x0 + 1.0f;
    f32 top = y0 + 1.0f;
    f32 right = x1 - 1.0f;
    f32 bottom = y1 - 1.0f;
    f32 half_w = (right - left) * 0.5f;
    f32 mid_x = left + half_w;
    f32 inner_x = right - half_w;
    f32 mid_y = top + (bottom - top) * 0.5f;

    if ((style & LIB_BEVEL_SUNKEN) != 0u) {
        colour_a = dark;
        colour_b = light;
    } else {
        colour_a = light;
        colour_b = dark;
    }

    switch (style & LIB_BEVEL_DIR_MASK) {
    case LIB_BEVEL_DIR_RIGHT:
        Lib_DrawTriangle(argb, left + 2.0f, top + 2.0f, right - 2.0f, mid_y,
                         left + 2.0f, bottom - 2.0f);
        Lib_DrawStrip6(colour_a, left + 2.0f, bottom - 3.0f, left, bottom,
                       left + 2.0f, top + 3.0f, left, top,
                       right - 3.0f, mid_y, right, mid_y);
        Lib_DrawStrip4(colour_b, left, bottom, left + 2.0f, bottom - 3.0f,
                       right - 4.0f, mid_y, right, mid_y);
        break;

    case (LIB_BEVEL_DIR_UP | LIB_BEVEL_DIR_RIGHT):
        Lib_DrawTriangle(argb, left + 3.0f, mid_y, right - 3.0f, top + 3.0f,
                         inner_x, bottom - 3.0f);
        Lib_DrawStrip6(colour_a, right, top, right - 3.0f, top + 3.0f,
                       left, mid_y, left + 3.0f, mid_y,
                       inner_x, bottom, inner_x, bottom - 3.0f);
        Lib_DrawStrip4(colour_b, right, top, inner_x, bottom,
                       inner_x, bottom - 3.0f, right - 3.0f, top + 3.0f);
        break;

    case (LIB_BEVEL_DIR_DOWN | LIB_BEVEL_DIR_RIGHT):
        Lib_DrawTriangle(argb, left + 3.0f, mid_y, inner_x, top + 2.0f,
                         right - 3.0f, bottom - 3.0f);
        Lib_DrawStrip6(colour_b, inner_x, top + 3.0f, inner_x, top,
                       right - 3.0f, bottom - 3.0f, right, bottom,
                       left + 3.0f, mid_y, left, mid_y);
        Lib_DrawStrip4(colour_a, inner_x, top, inner_x, top + 3.0f,
                       left + 3.0f, mid_y, left, mid_y);
        break;

    case LIB_BEVEL_DIR_DOWN:
        Lib_DrawTriangle(argb, left + 2.0f, top + 2.0f, right - 2.0f, top + 2.0f,
                         mid_x, bottom - 2.0f);
        Lib_DrawStrip6(colour_a, mid_x, bottom - 3.0f, mid_x, bottom,
                       left + 3.0f, top + 2.0f, left, top,
                       right - 3.0f, top + 2.0f, right, top);
        Lib_DrawStrip4(colour_b, right, top, mid_x, bottom,
                       mid_x, bottom - 3.0f, right - 3.0f, top + 2.0f);
        break;

    case LIB_BEVEL_DIR_UP:
        Lib_DrawTriangle(argb, mid_x, top + 2.0f, right - 2.0f, bottom - 2.0f,
                         left + 2.0f, bottom - 2.0f);
        Lib_DrawStrip4(colour_a, left, bottom, mid_x, top,
                       mid_x, top + 3.0f, left + 3.0f, bottom - 2.0f);
        Lib_DrawStrip6(colour_b, mid_x, top + 3.0f, mid_x, top,
                       right - 3.0f, bottom - 2.0f, right, bottom,
                       left + 3.0f, bottom - 2.0f, left, bottom);
        break;

    case (LIB_BEVEL_DIR_UP | LIB_BEVEL_DIR_LEFT):
        Lib_DrawTriangle(argb, left + 3.0f, top + 3.0f, right - 3.0f, mid_y,
                         inner_x, bottom - 3.0f);
        Lib_DrawStrip6(colour_a, right, mid_y, right - 3.0f, mid_y,
                       left, top, left + 3.0f, top + 3.0f,
                       inner_x, bottom, inner_x, bottom - 3.0f);
        Lib_DrawStrip4(colour_b, right - 3.0f, mid_y, right, mid_y,
                       inner_x, bottom, inner_x, bottom - 3.0f);
        break;

    case (LIB_BEVEL_DIR_DOWN | LIB_BEVEL_DIR_LEFT):
        Lib_DrawTriangle(argb, inner_x, top + 3.0f, right - 3.0f, mid_y,
                         left + 3.0f, bottom - 3.0f);
        Lib_DrawStrip6(colour_a, left + 3.0f, bottom - 3.0f, left, bottom,
                       inner_x, top + 3.0f, inner_x, top,
                       right - 3.0f, mid_y, right, mid_y);
        Lib_DrawStrip4(colour_b, right - 3.0f, mid_y, right, mid_y,
                       left, bottom, left + 3.0f, bottom - 3.0f);
        break;

    default:
        Lib_DrawTriangle(argb, left + 2.0f, mid_y, right - 2.0f, top + 2.0f,
                         right - 2.0f, bottom - 2.0f);
        Lib_DrawStrip4(colour_a, left, mid_y, right, top,
                       right - 2.0f, top + 3.0f, left + 3.0f, mid_y);
        Lib_DrawStrip6(colour_b, right - 2.0f, top + 3.0f, right, top,
                       right - 2.0f, bottom - 3.0f, right, bottom,
                       left + 3.0f, mid_y, left, mid_y);
        break;
    }
}
