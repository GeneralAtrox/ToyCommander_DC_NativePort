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

/* The callees take their colour and scratch state from r8..r13. */
static void publish_bevel_regs(u32 light_blue, u32 dark_red_word, u32 dark_green,
                               u32 argb, u32 colour_a, u32 colour_b)
{
    sh4_set_r(8, light_blue);
    sh4_set_r(9, dark_red_word);
    sh4_set_r(10, dark_green);
    sh4_set_r(11, argb);
    sh4_set_r(12, colour_a);
    sh4_set_r(13, colour_b);
}

/* The caller's r8..r13 are put back on exit. */
static void restore_caller_regs(const u32 *regs)
{
    sh4_set_r(8, regs[0]);
    sh4_set_r(9, regs[1]);
    sh4_set_r(10, regs[2]);
    sh4_set_r(11, regs[3]);
    sh4_set_r(12, regs[4]);
    sh4_set_r(13, regs[5]);
}

/* Draws an arrow-shaped bevel inside the rectangle (x0, y0)-(x1, y1), inset by one pixel.
 * The arrow points in the LIB_BEVEL_DIR_* direction given by style; LIB_BEVEL_SUNKEN swaps
 * the light and dark edges. The triangle uses argb itself, the strips the two edge colours. */
void Lib_DrawBevelArrow(u32 style, u32 argb, f32 x0, f32 y0, f32 x1, f32 y1)
{
    u32 caller_regs[6];
    u32 red = (argb >> 16) & 0xffu;
    u32 green = (argb >> 8) & 0xffu;
    u32 blue = argb & 0xffu;
    u32 light_blue = bevel_light_channel(blue);
    u32 dark_green = bevel_dark_channel(green);
    u32 dark_red_word = 0u;
    u32 light = bevel_colour(bevel_light_channel(red),
                             bevel_light_channel(green),
                             light_blue);
    u32 dark = bevel_colour(bevel_dark_channel(red),
                            dark_green,
                            bevel_dark_channel(blue));
    u32 colour_a;
    u32 colour_b;
    u32 strip_colour;

    f32 left = x0 + 1.0f;
    f32 top = y0 + 1.0f;
    f32 right = x1 - 1.0f;
    f32 bottom = y1 - 1.0f;
    f32 half_w = (right - left) * 0.5f;
    f32 mid_x = left + half_w;
    f32 inner_x = right - half_w;
    f32 mid_y = sh4_fmac(0.5f, bottom - top, top);

    if (red > 50u) {
        dark_red_word = (argb >> 16) - 50u;
    }

    caller_regs[0] = sh4_r(8);
    caller_regs[1] = sh4_r(9);
    caller_regs[2] = sh4_r(10);
    caller_regs[3] = sh4_r(11);
    caller_regs[4] = sh4_r(12);
    caller_regs[5] = sh4_r(13);

    if ((style & LIB_BEVEL_SUNKEN) != 0u) {
        colour_a = dark;
        colour_b = light;
    } else {
        colour_a = light;
        colour_b = dark;
    }

    switch (style & LIB_BEVEL_DIR_MASK) {
    case LIB_BEVEL_DIR_RIGHT:
        publish_bevel_regs(light_blue, dark_red_word, dark_green, argb, colour_a, colour_b);
        Lib_DrawTriangle(argb, left + 2.0f, top + 2.0f, right - 2.0f, mid_y,
                         left + 2.0f, bottom - 2.0f);
        Lib_DrawStrip6(sh4_r(12), left + 2.0f, bottom - 3.0f, left, bottom,
                       left + 2.0f, top + 3.0f, left, top,
                       right - 3.0f, mid_y, right, mid_y);
        strip_colour = sh4_r(13);
        restore_caller_regs(caller_regs);
        Lib_DrawStrip4(strip_colour, left, bottom, left + 2.0f, bottom - 3.0f,
                       right - 4.0f, mid_y, right, mid_y);
        break;

    case (LIB_BEVEL_DIR_UP | LIB_BEVEL_DIR_RIGHT):
        publish_bevel_regs(light_blue, dark_red_word, dark_green, argb, colour_a, colour_b);
        Lib_DrawTriangle(argb, left + 3.0f, mid_y, right - 3.0f, top + 3.0f,
                         inner_x, bottom - 3.0f);
        Lib_DrawStrip6(sh4_r(12), right, top, right - 3.0f, top + 3.0f,
                       left, mid_y, left + 3.0f, mid_y,
                       inner_x, bottom, inner_x, bottom - 3.0f);
        strip_colour = sh4_r(13);
        restore_caller_regs(caller_regs);
        Lib_DrawStrip4(strip_colour, right, top, inner_x, bottom,
                       inner_x, bottom - 3.0f, right - 3.0f, top + 3.0f);
        break;

    case (LIB_BEVEL_DIR_DOWN | LIB_BEVEL_DIR_RIGHT):
        publish_bevel_regs(light_blue, dark_red_word, dark_green, argb, colour_a, colour_b);
        Lib_DrawTriangle(argb, left + 3.0f, mid_y, inner_x, top + 2.0f,
                         right - 3.0f, bottom - 3.0f);
        Lib_DrawStrip6(sh4_r(13), inner_x, top + 3.0f, inner_x, top,
                       right - 3.0f, bottom - 3.0f, right, bottom,
                       left + 3.0f, mid_y, left, mid_y);
        strip_colour = sh4_r(12);
        restore_caller_regs(caller_regs);
        Lib_DrawStrip4(strip_colour, inner_x, top, inner_x, top + 3.0f,
                       left + 3.0f, mid_y, left, mid_y);
        break;

    case LIB_BEVEL_DIR_DOWN:
        publish_bevel_regs(light_blue, dark_red_word, dark_green, argb, colour_a, colour_b);
        Lib_DrawTriangle(argb, left + 2.0f, top + 2.0f, right - 2.0f, top + 2.0f,
                         mid_x, bottom - 2.0f);
        Lib_DrawStrip6(sh4_r(12), mid_x, bottom - 3.0f, mid_x, bottom,
                       left + 3.0f, top + 2.0f, left, top,
                       right - 3.0f, top + 2.0f, right, top);
        strip_colour = sh4_r(13);
        restore_caller_regs(caller_regs);
        Lib_DrawStrip4(strip_colour, right, top, mid_x, bottom,
                       mid_x, bottom - 3.0f, right - 3.0f, top + 2.0f);
        break;

    case LIB_BEVEL_DIR_UP:
        publish_bevel_regs(light_blue, dark_red_word, dark_green, argb, colour_a, colour_b);
        Lib_DrawTriangle(argb, mid_x, top + 2.0f, right - 2.0f, bottom - 2.0f,
                         left + 2.0f, bottom - 2.0f);
        Lib_DrawStrip4(sh4_r(12), left, bottom, mid_x, top,
                       mid_x, top + 3.0f, left + 3.0f, bottom - 2.0f);
        Lib_DrawStrip6(sh4_r(13), mid_x, top + 3.0f, mid_x, top,
                       right - 3.0f, bottom - 2.0f, right, bottom,
                       left + 3.0f, bottom - 2.0f, left, bottom);
        restore_caller_regs(caller_regs);
        return;

    case (LIB_BEVEL_DIR_UP | LIB_BEVEL_DIR_LEFT):
        publish_bevel_regs(light_blue, dark_red_word, dark_green, argb, colour_a, colour_b);
        Lib_DrawTriangle(argb, left + 3.0f, top + 3.0f, right - 3.0f, mid_y,
                         inner_x, bottom - 3.0f);
        Lib_DrawStrip6(sh4_r(12), right, mid_y, right - 3.0f, mid_y,
                       left, top, left + 3.0f, top + 3.0f,
                       inner_x, bottom, inner_x, bottom - 3.0f);
        strip_colour = sh4_r(13);
        restore_caller_regs(caller_regs);
        Lib_DrawStrip4(strip_colour, right - 3.0f, mid_y, right, mid_y,
                       inner_x, bottom, inner_x, bottom - 3.0f);
        break;

    case (LIB_BEVEL_DIR_DOWN | LIB_BEVEL_DIR_LEFT):
        publish_bevel_regs(light_blue, dark_red_word, dark_green, argb, colour_a, colour_b);
        Lib_DrawTriangle(argb, inner_x, top + 3.0f, right - 3.0f, mid_y,
                         left + 3.0f, bottom - 3.0f);
        Lib_DrawStrip6(sh4_r(12), left + 3.0f, bottom - 3.0f, left, bottom,
                       inner_x, top + 3.0f, inner_x, top,
                       right - 3.0f, mid_y, right, mid_y);
        strip_colour = sh4_r(13);
        restore_caller_regs(caller_regs);
        Lib_DrawStrip4(strip_colour, right - 3.0f, mid_y, right, mid_y,
                       left, bottom, left + 3.0f, bottom - 3.0f);
        break;

    default:
        publish_bevel_regs(light_blue, dark_red_word, dark_green, argb, colour_a, colour_b);
        Lib_DrawTriangle(argb, left + 2.0f, mid_y, right - 2.0f, top + 2.0f,
                         right - 2.0f, bottom - 2.0f);
        Lib_DrawStrip4(sh4_r(12), left, mid_y, right, top,
                       right - 2.0f, top + 3.0f, left + 3.0f, mid_y);
        Lib_DrawStrip6(sh4_r(13), right - 2.0f, top + 3.0f, right, top,
                       right - 2.0f, bottom - 3.0f, right, bottom,
                       left + 3.0f, mid_y, left, mid_y);
        restore_caller_regs(caller_regs);
        return;
    }
}
