#include "game.h"

/* Light edge channel: + LIB_BEVEL_LIGHT_DELTA, saturating at 255. */
static u8 bevel_light_channel(u32 c)
{
    if (c >= 225u) {
        return 0xffu;
    }
    return (u8)(c + LIB_BEVEL_LIGHT_DELTA);
}

/* Dark edge channel: + LIB_BEVEL_DARK_DELTA, or 0 when the channel is 50 or less. */
static u8 bevel_dark_channel(u32 c)
{
    if (c > 50u) {
        return (u8)(c + (u32)LIB_BEVEL_DARK_DELTA);
    }
    return 0u;
}

static void draw_bevel_vertex(TaVertexPos *v, f32 x, f32 y, f32 z, u32 argb, u32 pcw)
{
    v->zero = 0.0f;
    v->pos.x = x;
    v->pos.y = y;
    v->pos.z = z;
    PvrVertex_WriteColor(v, argb, pcw);
}

/* Draws a raised or sunken diamond (radio button) inside the rectangle (x0, y0)-(x1, y1) as 16 TA vertices.
 * The scratch fields copy the values each vertex was built from, as the original's stack frame held them. */
void Lib_DrawBevelDiamond(u32 style, u32 argb, f32 x0, f32 y0, f32 x1, f32 y1)
{
    struct {
        f32 mid_x;               /* 0x00 */
        f32 mid_y;               /* 0x04 */
        f32 coord_3;             /* 0x08 */
        f32 spill_y0_plus1;      /* 0x0c */
        f32 spill_x0_plus1;      /* 0x10 */
        f32 coord_4;             /* 0x14 */
        f32 coord_6;             /* 0x18 */
        f32 spill_y1;            /* 0x1c */
        u32 sunken;              /* 0x20 */
        f32 spill_x1;            /* 0x24 */
        f32 depth_15;            /* 0x28 */
        f32 depth_14;            /* 0x2c */
        f32 coord_15;            /* 0x30 */
        f32 coord_8;             /* 0x34 */
        f32 depth_12;            /* 0x38 */
        f32 depth_13;            /* 0x3c */
        f32 coord_13;            /* 0x40 */
        f32 depth_6;             /* 0x44 */
        f32 depth_9;             /* 0x48 */
        f32 coord_9;             /* 0x4c */
        f32 coord_5;             /* 0x50 */
        f32 depth_5;             /* 0x54 */
        f32 coord_11;            /* 0x58 */
        f32 depth_11;            /* 0x5c */
        f32 depth_16;            /* 0x60 */
        f32 depth_10;            /* 0x64 */
        f32 coord_2;             /* 0x68 */
        f32 depth_8;             /* 0x6c */
        f32 coord_7;             /* 0x70 */
        f32 depth_7;             /* 0x74 */
        f32 depth_4;             /* 0x78 */
        f32 depth_3;             /* 0x7c */
        f32 depth_2;             /* 0x80 */
        f32 coord_1;             /* 0x84 */
        f32 depth_1;             /* 0x88 */
        u32 lower_argb;          /* 0x8c */
        u8 dark_b;               /* 0x90 */
        u8 unknown_91[3];
        u8 light_r;              /* 0x94 */
        u8 unknown_95[3];
        u8 light_g;              /* 0x98 */
        u8 unknown_99[3];
        u8 dark_g;               /* 0x9c */
        u8 unknown_9d[3];
        u8 light_b;              /* 0xa0 */
        u8 unknown_a1[3];
        TaVertexPos vertex;      /* 0xa4 */
        u32 saved_pr;            /* 0xb4 */
        u32 saved_r8;            /* 0xb8 */
        u32 saved_r9;            /* 0xbc */
        u32 saved_r10;           /* 0xc0 */
        u32 saved_r11;           /* 0xc4 */
        u32 saved_r12;           /* 0xc8 */
        u32 saved_r13;           /* 0xcc */
    } frame;
    u32 red;
    u32 green;
    u32 blue;
    u8 light_r;
    u8 light_g;
    u8 light_b;
    u8 dark_r;
    u8 dark_g;
    u8 dark_b;
    u32 light_argb;
    u32 dark_argb;
    u32 lower_argb;
    u32 top_left_argb;
    u32 bottom_right_argb;
    u32 sunken;
    f32 mid_x;
    f32 mid_y;
    f32 x0_plus1;
    f32 y0_plus1;
    f32 x0_plus3;
    f32 y0_plus3;
    f32 x0_far;
    f32 y0_far;
    f32 x1_minus2;
    f32 y1_minus2;
    f32 depth;

    frame.saved_pr = 0u;
    frame.saved_r8 = sh4_r(8);
    frame.saved_r9 = sh4_r(9);
    frame.saved_r10 = sh4_r(10);
    frame.saved_r11 = sh4_r(11);
    frame.saved_r12 = sh4_r(12);
    frame.saved_r13 = sh4_r(13);

    frame.spill_x1 = x1;
    frame.spill_y1 = y1;
    sunken = style & LIB_BEVEL_SUNKEN;
    frame.sunken = sunken;

    red = (argb >> 16) & 0xffu;
    green = (argb >> 8) & 0xffu;
    blue = argb & 0xffu;

    light_r = bevel_light_channel(red);
    light_g = bevel_light_channel(green);
    light_b = bevel_light_channel(blue);
    dark_r = bevel_dark_channel(red);
    dark_g = bevel_dark_channel(green);
    dark_b = bevel_dark_channel(blue);
    frame.light_r = light_r;
    frame.light_g = light_g;
    frame.light_b = light_b;
    frame.dark_g = dark_g;
    frame.dark_b = dark_b;

    light_argb = 0xff000000u | ((u32)light_r << 16) | ((u32)light_g << 8) | (u32)light_b;
    dark_argb = 0xff000000u | ((u32)dark_r << 16) | ((u32)dark_g << 8) | (u32)dark_b;
    if (sunken != 0u) {
        top_left_argb = dark_argb;
        bottom_right_argb = light_argb;
    } else {
        top_left_argb = light_argb;
        bottom_right_argb = dark_argb;
    }

    mid_x = sh4_fmac(0.5f, x1 - x0, x0);
    mid_y = sh4_fmac(0.5f, y1 - y0, y0);
    frame.mid_x = mid_x;
    frame.mid_y = mid_y;

    /* Gradient style: submit the header at g_pvrHeaders[5] first, and draw the lower edges in opaque black. */
    if ((style & LIB_BEVEL_GRADIENT) != 0u) {
        PvrHeader_Submit(&g_pvrHeaders[5]);
        lower_argb = 0xff000000u;
    } else {
        lower_argb = argb;
    }
    frame.lower_argb = lower_argb;

    x0_plus1 = x0 + 1.0f;
    y0_plus1 = y0 + 1.0f;
    x0_plus3 = x0 + 3.0f;
    y0_plus3 = y0 + 3.0f;
    x0_far = x0_plus1 + 2.0f;
    y0_far = y0_plus1 + 2.0f;
    x1_minus2 = x1 - 2.0f;
    y1_minus2 = y1 - 2.0f;

    depth = g_spriteDepthNoAlpha;
    frame.depth_1 = depth;
    frame.coord_1 = x0_plus3;
    draw_bevel_vertex(&frame.vertex, x0_plus3, mid_y, depth, argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_2 = depth;
    frame.coord_2 = y0_plus3;
    draw_bevel_vertex(&frame.vertex, mid_x, y0_plus3, depth, argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_3 = depth;
    frame.coord_3 = y1_minus2;
    draw_bevel_vertex(&frame.vertex, mid_x, y1_minus2, depth, lower_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_4 = depth;
    frame.coord_4 = x1_minus2;
    draw_bevel_vertex(&frame.vertex, x1_minus2, mid_y, depth, lower_argb, PVR_PCW_VERTEX_END);

    frame.spill_x0_plus1 = x0_plus1;
    frame.spill_y0_plus1 = y0_plus1;

    depth = g_spriteDepthNoAlpha;
    frame.depth_5 = depth;
    frame.coord_5 = y0_plus1;
    draw_bevel_vertex(&frame.vertex, mid_x, y0_plus1, depth, top_left_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_6 = depth;
    frame.coord_6 = y0_far;
    draw_bevel_vertex(&frame.vertex, mid_x, y0_far, depth, top_left_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_7 = depth;
    frame.coord_7 = x0_plus1;
    draw_bevel_vertex(&frame.vertex, x0_plus1, mid_y, depth, top_left_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_8 = depth;
    frame.coord_8 = x0_far;
    draw_bevel_vertex(&frame.vertex, x0_far, mid_y, depth, top_left_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_9 = depth;
    frame.coord_9 = y1;
    draw_bevel_vertex(&frame.vertex, mid_x, y1, depth, top_left_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_10 = depth;
    draw_bevel_vertex(&frame.vertex, mid_x, y1_minus2, depth, top_left_argb, PVR_PCW_VERTEX_END);

    depth = g_spriteDepthNoAlpha;
    frame.depth_11 = depth;
    frame.coord_11 = y1;
    draw_bevel_vertex(&frame.vertex, mid_x, y1, depth, bottom_right_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_12 = depth;
    draw_bevel_vertex(&frame.vertex, mid_x, y1_minus2, depth, bottom_right_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_13 = depth;
    frame.coord_13 = x1;
    draw_bevel_vertex(&frame.vertex, x1, mid_y, depth, bottom_right_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_14 = depth;
    draw_bevel_vertex(&frame.vertex, x1_minus2, mid_y, depth, bottom_right_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_15 = depth;
    frame.coord_15 = y0_plus1;
    draw_bevel_vertex(&frame.vertex, mid_x, y0_plus1, depth, bottom_right_argb, PVR_PCW_VERTEX);

    depth = g_spriteDepthNoAlpha;
    frame.depth_16 = depth;
    draw_bevel_vertex(&frame.vertex, mid_x, y0_far, depth, bottom_right_argb, PVR_PCW_VERTEX_END);
}
