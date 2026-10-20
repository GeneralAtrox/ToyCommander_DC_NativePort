#include "game.h"

/* Stores one word or float at a guest address (TA window addresses included). */
static void put_u32(u32 addr, u32 value)
{
    *(u32 *)(uintptr_t)addr = value;
}

static void put_f32(u32 addr, f32 value)
{
    *(f32 *)(uintptr_t)addr = value;
}

static u32 get_u32(u32 addr)
{
    return *(u32 *)(uintptr_t)addr;
}

/* A 32-byte colour block: the base colour, then a zero offset colour. */
static void put_colour_block(u32 block, f32 alpha, f32 red, f32 green, f32 blue)
{
    put_f32(block, alpha);
    put_f32(block + 4u, red);
    put_f32(block + 8u, green);
    put_f32(block + 12u, blue);
    put_u32(block + 16u, 0u);
    put_u32(block + 20u, 0u);
    put_u32(block + 24u, 0u);
    put_u32(block + 28u, 0u);
}

/* The control word and position of a vertex block. */
static void put_vertex_xy(u32 block, u32 pcw, f32 x, f32 y)
{
    put_u32(block, pcw);
    put_f32(block + 4u, x);
    put_f32(block + 8u, y);
}

/* Words 6 and 7 of a vertex block: the words the store queue kept from the previous block. */
static void put_vertex_keep(u32 block, u32 keep6, u32 keep7)
{
    put_u32(block + 24u, keep6);
    put_u32(block + 28u, keep7);
}

/* Emits a textured quad as a four-vertex TA strip, with the same colour on every vertex.
 * xy4 holds x0, y0 .. x3, y3; rgb the colour; uvRect u0, v0, u1, v1. The blocks go out
 * back to front: in the store-queue window every word of each block is written. */
void Lib_VtxEmitTexQuad(const f32 *xy4, const f32 *rgb, const f32 *uvRect, f32 z)
{
    u32 strip = sh4_r(14);
    u32 in_window;
    u32 keep6 = 0u;
    u32 keep7 = 0u;
    f32 alpha;
    f32 red;
    f32 green;
    f32 blue;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 x3;
    f32 y3;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;

    in_window = ((strip & 0xfc000000u) == 0xe0000000u) ? 1u : 0u;

    if (in_window) {
        keep6 = get_u32(strip - 0x28u);
        keep7 = get_u32(strip - 0x24u);
    }

    alpha = g_vtxAlpha;
    red = rgb[0];
    green = rgb[1];
    blue = rgb[2];
    sh4_fschg();

    u0 = uvRect[0];
    v0 = uvRect[1];
    u1 = uvRect[2];
    v1 = uvRect[3];

    put_colour_block(strip + 0xe0u, alpha, red, green, blue);

    x0 = xy4[0];
    y0 = xy4[1];
    x1 = xy4[2];
    y1 = xy4[3];
    x2 = xy4[4];
    y2 = xy4[5];
    x3 = xy4[6];
    y3 = xy4[7];
    sh4_fschg();

    /* Vertex 3 (u1, v1) */
    put_vertex_xy(strip + 0xc0u, PVR_PCW_VERTEX_END, x3, y3);
    put_f32(strip + 0xccu, z);
    put_f32(strip + 0xd0u, u1);
    put_f32(strip + 0xd4u, v1);
    if (in_window) {
        put_vertex_keep(strip + 0xc0u, keep6, keep7);
    }

    if (in_window) {
        put_colour_block(strip + 0xa0u, alpha, red, green, blue);
    }

    /* Vertex 2 (u1, v0) */
    put_vertex_xy(strip + 0x80u, PVR_PCW_VERTEX, x2, y2);
    put_f32(strip + 0x94u, v0);
    if (in_window) {
        put_f32(strip + 0x8cu, z);
        put_f32(strip + 0x90u, u1);
        put_vertex_keep(strip + 0x80u, keep6, keep7);
    }

    if (in_window) {
        put_colour_block(strip + 0x60u, alpha, red, green, blue);
    }

    /* Vertex 1 (u0, v1) */
    put_vertex_xy(strip + 0x40u, PVR_PCW_VERTEX, x1, y1);
    put_f32(strip + 0x50u, u0);
    put_f32(strip + 0x54u, v1);
    if (in_window) {
        put_f32(strip + 0x4cu, z);
        put_vertex_keep(strip + 0x40u, keep6, keep7);
    }

    if (in_window) {
        put_colour_block(strip + 0x20u, alpha, red, green, blue);
    }

    /* Vertex 0 (u0, v0) */
    put_vertex_xy(strip + 0x00u, PVR_PCW_VERTEX, x0, y0);
    put_f32(strip + 0x14u, v0);
    if (in_window) {
        put_f32(strip + 0x0cu, z);
        put_f32(strip + 0x10u, u0);
        put_vertex_keep(strip + 0x00u, keep6, keep7);
    }

    sh4_set_r(14, strip + 0x100u);
    sh4_set_fr(0, x0);
    sh4_set_fr(1, y0);
    sh4_set_fr(2, x1);
    sh4_set_fr(3, y1);
    sh4_set_fr(4, x2);
    sh4_set_fr(5, y2);
    sh4_set_fr(6, x3);
    sh4_set_fr(7, y3);
    sh4_set_fr(8, u0);
    sh4_set_fr(9, v0);
    sh4_set_fr(10, u1);
    sh4_set_fr(11, v1);
}
