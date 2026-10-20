#include "tc_rt.h"

/* Store-queue window address -> the RAM address the port maps it onto. */
static u32 sq_ram(u32 addr)
{
    return (addr & 0x00ffffffu) | 0x8c000000u;
}

/* A 32-byte block sent by pref from SQ1 holding the colour words (base colour, then zero offset colour). */
static void sq_colour_block(u32 base, f32 c0, f32 c1, f32 c2, f32 c3)
{
    wrf32(base, c0);
    wrf32(base + 4u, c1);
    wrf32(base + 8u, c2);
    wrf32(base + 12u, c3);
    wr32(base + 16u, 0u);
    wr32(base + 20u, 0u);
    wr32(base + 24u, 0u);
    wr32(base + 28u, 0u);
}

void fn_8c075898(u32 param_r4, u32 param_r5, u32 param_r6)
{
    u32 r4 = param_r4;
    u32 r5 = param_r5;
    u32 r6 = param_r6;
    u32 r14 = sh4_r(14);
    u32 win;
    u32 w6 = 0u;
    u32 w7 = 0u;
    f32 fpul_fr4;
    f32 col0;
    f32 col1;
    f32 col2;
    f32 col3;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    f32 fr11;

    /* The sends (pref) only move 32-byte blocks when the destination is in the store-queue window. */
    win = ((r14 & 0xfc000000u) == 0xe0000000u) ? 1u : 0u;

    fpul_fr4 = sh4_fr(4);
    r14 = r14 + 0x100u;
    if (win) {
        /* Words 6 and 7 of every SQ0 block: the queue still holds the words 6 and 7 of the block 0x40 below. */
        w6 = rd32(sq_ram(r14 - 0x128u));
        w7 = rd32(sq_ram(r14 - 0x124u));
    }

    fr0 = rdf32(0x8c0fc3b0u);
    fr1 = rdf32(r5);
    r5 = r5 + 4u;
    fr2 = rdf32(r5);
    r5 = r5 + 4u;
    fr3 = rdf32(r5);
    r5 = r5 + 4u;
    col0 = fr0;
    col1 = fr1;
    col2 = fr2;
    col3 = fr3;

    sh4_fschg();

    fr8 = rdf32(r6);
    fr9 = rdf32(r6 + 4u);
    r6 = r6 + 8u;
    fr10 = rdf32(r6);
    fr11 = rdf32(r6 + 4u);

    /* pref @R-0x20: block 0xe0 (SQ1), every word stored */
    sq_colour_block(r14 - 0x20u, col0, col1, col2, col3);

    fr0 = rdf32(r4);
    fr1 = rdf32(r4 + 4u);
    r4 = r4 + 8u;
    fr2 = rdf32(r4);
    fr3 = rdf32(r4 + 4u);
    r4 = r4 + 8u;
    fr4 = rdf32(r4);
    fr5 = rdf32(r4 + 4u);
    r4 = r4 + 8u;
    fr6 = rdf32(r4);
    fr7 = rdf32(r4 + 4u);

    sh4_fschg();

    /* pref @R-0x40: block 0xc0 (SQ0): x3, y3, z, uvRect[2], uvRect[3]; words 6, 7 from the queue */
    wr32(r14 - 0x40u, 0xf0000000u);
    wrf32(r14 - 0x3cu, fr6);
    wrf32(r14 - 0x38u, fr7);
    wrf32(r14 - 0x34u, fpul_fr4);
    wrf32(r14 - 0x30u, fr10);
    wrf32(r14 - 0x2cu, fr11);
    if (win) {
        wr32(r14 - 0x28u, w6);
        wr32(r14 - 0x24u, w7);
    }

    /* pref @R-0x60: block 0xa0 (SQ1), nothing stored: the colour block again */
    if (win) {
        sq_colour_block(r14 - 0x60u, col0, col1, col2, col3);
    }

    /* pref @R-0x80: block 0x80 (SQ0): x2, y2, z, uvRect[2], uvRect[1] */
    wr32(r14 - 0x80u, 0xe0000000u);
    wrf32(r14 - 0x7cu, fr4);
    wrf32(r14 - 0x78u, fr5);
    wrf32(r14 - 0x6cu, fr9);
    if (win) {
        wrf32(r14 - 0x74u, fpul_fr4);
        wrf32(r14 - 0x70u, fr10);
        wr32(r14 - 0x68u, w6);
        wr32(r14 - 0x64u, w7);
    }

    /* pref @R-0xa0: block 0x60 (SQ1), nothing stored: the colour block again */
    if (win) {
        sq_colour_block(r14 - 0xa0u, col0, col1, col2, col3);
    }

    /* pref @R-0xc0: block 0x40 (SQ0): x1, y1, z, uvRect[0], uvRect[3] */
    wr32(r14 - 0xc0u, 0xe0000000u);
    wrf32(r14 - 0xbcu, fr2);
    wrf32(r14 - 0xb8u, fr3);
    wrf32(r14 - 0xb0u, fr8);
    wrf32(r14 - 0xacu, fr11);
    if (win) {
        wrf32(r14 - 0xb4u, fpul_fr4);
        wr32(r14 - 0xa8u, w6);
        wr32(r14 - 0xa4u, w7);
    }

    /* pref @R-0xe0: block 0x20 (SQ1), nothing stored: the colour block again */
    if (win) {
        sq_colour_block(r14 - 0xe0u, col0, col1, col2, col3);
    }

    /* pref @R-0x100: block 0x00 (SQ0): x0, y0, z, uvRect[0], uvRect[1] */
    wr32(r14 - 0x100u, 0xe0000000u);
    wrf32(r14 - 0xfcu, fr0);
    wrf32(r14 - 0xf8u, fr1);
    wrf32(r14 - 0xecu, fr9);
    if (win) {
        wrf32(r14 - 0xf4u, fpul_fr4);
        wrf32(r14 - 0xf0u, fr8);
        wr32(r14 - 0xe8u, w6);
        wr32(r14 - 0xe4u, w7);
    }

    sh4_set_r(14, r14);
    sh4_set_fr(0, fr0);
    sh4_set_fr(1, fr1);
    sh4_set_fr(2, fr2);
    sh4_set_fr(3, fr3);
    sh4_set_fr(4, fr4);
    sh4_set_fr(5, fr5);
    sh4_set_fr(6, fr6);
    sh4_set_fr(7, fr7);
    sh4_set_fr(8, fr8);
    sh4_set_fr(9, fr9);
    sh4_set_fr(10, fr10);
    sh4_set_fr(11, fr11);
}
