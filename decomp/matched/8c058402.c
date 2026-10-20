#include "tc_rt.h"

/* Store-queue fill for one word of a 32-byte block sent by pref. Only a store-queue block (r14 in
 * 0xe0000000..0xe3ffffff) keeps the block it sent 0x40 bytes earlier; a RAM block is left alone. */
static void sq_copy_word(u32 sq, u32 a, u32 off)
{
    if (sq != 0u) {
        wr32(a + off, rd32(a - 0x40u + off));
    }
}

void fn_8c058402(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    u32 b;
    u32 sq;
    u32 r2;
    u32 r3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;

    (void)param_5;

    b = sh4_r(14);
    sq = (((b & 0xfc000000u) == 0xe0000000u) ? 1u : 0u);
    fr7 = rdf32(0x8c0585a4u);
    fr4 = rdf32(0x8c0585a8u);
    fr5 = rdf32(0x8c0585acu);
    fr6 = 1.0f;

    wr32(b + 0x0c, 0);
    wr32(b + 0x08, 0);
    wr32(b + 0x04, 0);
    wr32(b + 0x00, param_1);
    fr6 = -fr6;

    /* pref @b: words 0x00..0x0c stored, 0x10..0x1c not */
    sq_copy_word(sq, b, 0x10);
    sq_copy_word(sq, b, 0x14);
    sq_copy_word(sq, b, 0x18);
    sq_copy_word(sq, b, 0x1c);

    r3 = rd32(0x8c0585b0u);
    wrf32(b + 0x4c, fr4);
    wrf32(b + 0x48, fr7);
    wrf32(b + 0x44, fr5);
    wrf32(b + 0x40, fr4);
    wrf32(b + 0x3c, fr4);
    wrf32(b + 0x38, fr5);
    wrf32(b + 0x34, fr6);
    wrf32(b + 0x30, fr4);
    wrf32(b + 0x2c, fr5);
    wrf32(b + 0x28, fr6);
    wrf32(b + 0x24, fr7);
    wr32(b + 0x20, r3);

    /* pref @b+0x20: whole block stored */

    /* pref @b+0x40: 0x40..0x4c stored, 0x50..0x5c not */
    sq_copy_word(sq, b + 0x40, 0x10);
    sq_copy_word(sq, b + 0x40, 0x14);
    sq_copy_word(sq, b + 0x40, 0x18);
    sq_copy_word(sq, b + 0x40, 0x1c);

    /* pref @b+0x60: nothing stored */
    sq_copy_word(sq, b + 0x60, 0x00);
    sq_copy_word(sq, b + 0x60, 0x04);
    sq_copy_word(sq, b + 0x60, 0x08);
    sq_copy_word(sq, b + 0x60, 0x0c);
    sq_copy_word(sq, b + 0x60, 0x10);
    sq_copy_word(sq, b + 0x60, 0x14);
    sq_copy_word(sq, b + 0x60, 0x18);
    sq_copy_word(sq, b + 0x60, 0x1c);

    /* pref @b+0x80: nothing stored */
    sq_copy_word(sq, b + 0x80, 0x00);
    sq_copy_word(sq, b + 0x80, 0x04);
    sq_copy_word(sq, b + 0x80, 0x08);
    sq_copy_word(sq, b + 0x80, 0x0c);
    sq_copy_word(sq, b + 0x80, 0x10);
    sq_copy_word(sq, b + 0x80, 0x14);
    sq_copy_word(sq, b + 0x80, 0x18);
    sq_copy_word(sq, b + 0x80, 0x1c);

    r2 = rd32(0x8c0585b4u);
    wr32(b + 0xa0, r2);

    r3 = rd32(0x8cffe000u);
    sh4_set_r(14, b + 0xc0);
    wr32(b + 0xbc, r3);
    wr32(b + 0xb8, param_4);
    wr32(b + 0xb4, param_3);
    wr32(b + 0xb0, param_2);

    /* pref @b+0xb0 (block b+0xa0): 0xa0, 0xb0..0xbc stored, 0xa4..0xac not */
    sq_copy_word(sq, b + 0xa0, 0x04);
    sq_copy_word(sq, b + 0xa0, 0x08);
    sq_copy_word(sq, b + 0xa0, 0x0c);
}
