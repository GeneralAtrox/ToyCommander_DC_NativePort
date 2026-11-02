#include "game.h"

enum {
    SQ_BLOCK_WORDS = 8,  /* words per 32-byte store-queue block */
    QUAD_BYTES = 0x100   /* four vertices of two blocks each */
};

/* One 32-byte colour block sent from SQ1: the base colour (alpha, r, g, b), then a zero offset colour. */
static void put_colour_block(u32 *block, const f32 colour[4])
{
    f32 *words = (f32 *)block;

    words[0] = colour[0];
    words[1] = colour[1];
    words[2] = colour[2];
    words[3] = colour[3];
    block[4] = 0u;
    block[5] = 0u;
    block[6] = 0u;
    block[7] = 0u;
}

/*
 * Emits a textured quad as a 4-vertex TA strip at the TA write pointer (r14), writing it back to front
 * through the store queues: each vertex is a position/UV block followed by a colour block. xy4 holds the
 * four corners (x, y pairs), uvRect = {u0, v0, u1, v1}. r14 is left 0x100 bytes on.
 * Every input is read before the store that may overwrite it, as the original does.
 */
void Lib_VtxEmitTexQuad(const f32 *xy4, const f32 *rgb, const f32 *uvRect, f32 z)
{
    u32 start = sh4_r(14);
    u32 *quad = (u32 *)(uintptr_t)start;
    f32 *quadf = (f32 *)quad;
    /* Pointing into the store-queue window: each pref sends a whole block, carried words included. */
    int inWindow = (start & 0xfc000000u) == 0xe0000000u;
    u32 carried6 = 0u;
    u32 carried7 = 0u;
    f32 colour[4];
    f32 u0, v0, u1, v1;
    f32 x0, y0, x1, y1, x2, y2, x3, y3;

    if (inWindow) {
        /* Words 6 and 7 the SQ0 queue still holds: those of the block 0x40 below the quad. */
        u32 *below = (u32 *)(uintptr_t)(start - 0x40u);
        carried6 = below[6];
        carried7 = below[7];
    }

    colour[0] = g_vtxAlpha;
    colour[1] = rgb[0];
    colour[2] = rgb[1];
    colour[3] = rgb[2];

    sh4_fschg();
    u0 = uvRect[0];
    v0 = uvRect[1];
    u1 = uvRect[2];
    v1 = uvRect[3];

    /* Vertex 3 colour (SQ1), every word stored. */
    put_colour_block(quad + 7 * SQ_BLOCK_WORDS, colour);

    x0 = xy4[0];
    y0 = xy4[1];
    x1 = xy4[2];
    y1 = xy4[3];
    x2 = xy4[4];
    y2 = xy4[5];
    x3 = xy4[6];
    y3 = xy4[7];
    sh4_fschg();

    /* Vertex 3 (SQ0): the end of the strip. */
    quad[6 * SQ_BLOCK_WORDS + 0] = PVR_PCW_VERTEX_END;
    quadf[6 * SQ_BLOCK_WORDS + 1] = x3;
    quadf[6 * SQ_BLOCK_WORDS + 2] = y3;
    quadf[6 * SQ_BLOCK_WORDS + 3] = z;
    quadf[6 * SQ_BLOCK_WORDS + 4] = u1;
    quadf[6 * SQ_BLOCK_WORDS + 5] = v1;
    if (inWindow) {
        quad[6 * SQ_BLOCK_WORDS + 6] = carried6;
        quad[6 * SQ_BLOCK_WORDS + 7] = carried7;
        /* SQ1 resends the same colour block for vertex 2. */
        put_colour_block(quad + 5 * SQ_BLOCK_WORDS, colour);
    }

    /* Vertex 2: z and u carried from vertex 3 in the queue. */
    quad[4 * SQ_BLOCK_WORDS + 0] = PVR_PCW_VERTEX;
    quadf[4 * SQ_BLOCK_WORDS + 1] = x2;
    quadf[4 * SQ_BLOCK_WORDS + 2] = y2;
    quadf[4 * SQ_BLOCK_WORDS + 5] = v0;
    if (inWindow) {
        quadf[4 * SQ_BLOCK_WORDS + 3] = z;
        quadf[4 * SQ_BLOCK_WORDS + 4] = u1;
        quad[4 * SQ_BLOCK_WORDS + 6] = carried6;
        quad[4 * SQ_BLOCK_WORDS + 7] = carried7;
        put_colour_block(quad + 3 * SQ_BLOCK_WORDS, colour);
    }

    /* Vertex 1: z carried. */
    quad[2 * SQ_BLOCK_WORDS + 0] = PVR_PCW_VERTEX;
    quadf[2 * SQ_BLOCK_WORDS + 1] = x1;
    quadf[2 * SQ_BLOCK_WORDS + 2] = y1;
    quadf[2 * SQ_BLOCK_WORDS + 4] = u0;
    quadf[2 * SQ_BLOCK_WORDS + 5] = v1;
    if (inWindow) {
        quadf[2 * SQ_BLOCK_WORDS + 3] = z;
        quad[2 * SQ_BLOCK_WORDS + 6] = carried6;
        quad[2 * SQ_BLOCK_WORDS + 7] = carried7;
        put_colour_block(quad + 1 * SQ_BLOCK_WORDS, colour);
    }

    /* Vertex 0: z and u carried. */
    quad[0] = PVR_PCW_VERTEX;
    quadf[1] = x0;
    quadf[2] = y0;
    quadf[5] = v0;
    if (inWindow) {
        quadf[3] = z;
        quadf[4] = u0;
        quad[6] = carried6;
        quad[7] = carried7;
    }

    /* The registers the original leaves behind: the corners in fr0..fr7, the UV rectangle in fr8..fr11. */
    sh4_set_r(14, start + (u32)QUAD_BYTES);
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
