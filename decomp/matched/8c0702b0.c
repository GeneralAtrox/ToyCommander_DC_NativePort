#include "tc_rt.h"

/* Store-queue model for a pref @a that sends the 32-byte block at a (a is 0x20-aligned).
 * Words first_word..7 were not stored by the original since the queue last sent this slot,
 * so the queue still holds the block sent 0x40 bytes earlier: copy those words from a-0x40. */
static void sq_fill_rest(u32 a, u32 first_word)
{
    u32 j;
    /* pref only sends a block when it addresses the store-queue window (0xe0000000..0xe3ffffff);
       for an ordinary RAM address it is a cache hint and does nothing. */
    if ((a & 0xfc000000u) != 0xe0000000u) {
        return;
    }
    for (j = first_word; j < 8u; j++) {
        wr32(a + 4u * j, rd32(a - 0x40u + 4u * j));
    }
}

void fn_8c0702b0(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    u32 r14v;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8;
    TcArgs args = {{0, 0, 0, 0},
                   {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                   {0, 0, 0, 0, 0, 0, 0, 0},
                   {0, 0, 0, 0}};

    r14v = sh4_r(14);

    /* mov.l r13,@-r15 ; sts.l PR,@-r15 ; add #-8,r15
       (the PR slot is not modelled: PR is not reachable from C) */
    wr32(0x8cffdffcu, sh4_r(13));

    /* mov.l r7,@(4,r15) */
    wr32(0x8cffdff4u, param_3);

    /* fmov.s @r6,fr3 ; fmov.s @r4,fr4 ; fmov.s @r3,fr5 ; fsub fr3,fr4 */
    fr3 = rdf32(param_2);
    fr4 = rdf32(param_1);
    fr5 = rdf32(0x8c0fd600u);
    fr4 = fr4 - fr3;
    /* fmov.s @r0,fr3 (r0 = 0x8c070500) */
    fr3 = rdf32(0x8c070500u);
    /* fmov.s @r2,fr6 */
    fr6 = rdf32(0x8c0fd5fcu);
    /* fmov fr4,fr2 ; fabs fr2 */
    fr2 = fr4;
    if (fr2 < 0.0f) {
        fr2 = -fr2;
    }
    /* fcmp/gt fr3,fr2 ; bf/s ; delay slot: r7 = r14 */
    if (fr2 > fr3) {
        fr2 = rdf32(param_1);
        fr1 = fr4;
        fr2 = fr2 - fr6;
        fr4 = fr2;
        fr4 = fr4 / fr1; /* delay slot of bra: fdiv fr1,fr4 */
    } else {
        fr4 = 1.0f; /* fldi1 fr4 */
    }

    /* fmov.s fr6,@r7 ; fmov fr5,@(r0,r7) with r0 = 12 */
    wrf32(r14v, fr6);
    wrf32(r14v + 12u, fr5);

    /* fmov.s @(4,r6),fr3 ; fmov.s @r6,fr8 ; fmov.s @(4,r4),fr6 */
    fr3 = rdf32(param_2 + 4u);
    fr8 = rdf32(param_2);
    fr6 = rdf32(param_1 + 4u);
    /* fmul fr8,fr3 */
    fr3 = fr3 * fr8;
    /* fmov fr4,fr0 */
    fr0 = fr4;
    /* fmov.s @(8,r4),fr2 */
    fr2 = rdf32(param_1 + 8u);
    /* fmov fr3,fr7 ; fsub fr6,fr7 */
    fr7 = fr3;
    fr7 = fr7 - fr6;
    /* fmov.s @(8,r6),fr3 ; fmul fr8,fr3 */
    fr3 = rdf32(param_2 + 8u);
    fr3 = fr3 * fr8;
    /* fmac fr0,fr7,fr6 */
    fr6 = fr6 + fr0 * fr7;
    /* fmov fr3,fr8 ; fsub fr2,fr8 */
    fr8 = fr3;
    fr8 = fr8 - fr2;
    /* fmov fr6,fr3 ; fmul fr5,fr3 ; fmov fr3,@(4,r7) */
    fr3 = fr6;
    fr3 = fr3 * fr5;
    wrf32(r14v + 4u, fr3);
    /* fmov.s @(8,r4),fr3 ; fmac fr0,fr8,fr3 ; fmul fr5,fr3 ; fmov fr3,@(8,r7) */
    fr3 = rdf32(param_1 + 8u);
    fr3 = fr3 + fr0 * fr8;
    fr3 = fr3 * fr5;
    wrf32(r14v + 8u, fr3);

    /* fmov.s fr4,@r15 */
    wrf32(0x8cffdff0u, fr4);

    /* mov.l @(4,r15),r6 (= param_3) ; jsr @r3 ; delay slot: r4 = r13 (= entry r14) */
    args.r[0] = r14v;
    args.r[1] = param_r5;
    args.r[2] = param_3;
    args.r[3] = r14v;
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    args.fr[3] = fr7;
    args.fr[4] = fr8;
    (void)tc_callf(0x8c074f18u, &args);

    /* mov.l r2,@r14 with r2 = 0xe0000000 */
    wr32(r14v, 0xe0000000u);
    /* pref @r14 (words 0..3 were stored above, word 0 just now): send block r14v */
    sq_fill_rest(r14v, 4u);
    /* r14 += 0x20 ; r4 = r14 ; r14 += 0x20 ; fmov.s @r3,fr3 ; fmov.s fr3,@r4 */
    fr3 = rdf32(0x8c0fc3b0u);
    wrf32(r14v + 0x20u, fr3);
    /* pref @r4 : send block r14v + 0x20 (word 0 stored just above) */
    sq_fill_rest(r14v + 0x20u, 1u);
    sh4_set_r(14, r14v + 0x40u);

    /* add #8,r15 ; lds.l @r15+,PR ; rts ; mov.l @r15+,r13 (r13 restored: unchanged) */
}
