#include "tc_rt.h"

void fn_8c06fd38(u32 param_1, u32 param_2, u32 param_3, u32 param_r5)
{
    u32 r13_entry;
    u32 e;
    u32 e2;
    u32 blk;
    f32 a0;
    f32 b0;
    f32 d;
    f32 ad;
    f32 c;
    f32 g1;
    f32 g2;
    f32 s;
    f32 a1;
    f32 p2_1;
    f32 p2_0;
    f32 p1_1;
    f32 t1;
    f32 p1_2;
    f32 f8;
    f32 p2_2;
    f32 t2;
    f32 prod;
    f32 x1;
    f32 x6;
    f32 prod2;
    f32 x2;
    f32 g3;
    TcArgs args = {{0}, {0}, {0}, {0}};

    /* mov.l r13,@-r15 ; add #-8 frame; mov.l r7,@(4,r15) */
    r13_entry = sh4_r(13);
    e = sh4_r(14);
    wr32(0x8cffdffc, r13_entry);
    wr32(0x8cffdff4, param_3);

    /* d = *p1 - *p2 ; c = threshold ; g1 = 0x8c0fd600 ; g2 = 0x8c0fd5fc */
    a0 = rdf32(param_1);
    b0 = rdf32(param_2);
    d = a0 - b0;
    c = rdf32(0x8c06ff4c);
    g1 = rdf32(0x8c0fd600);
    g2 = rdf32(0x8c0fd5fc);

    /* if (|d| > c) s = (*p1 - g2) / d else s = 1.0 */
    ad = d;
    if (d < 0.0f) {
        ad = -d;
    }
    if (ad > c) {
        a1 = rdf32(param_1);
        s = (a1 - g2) / d;
    } else {
        s = 1.0f;
    }

    /* stores into the output block at r14 */
    wrf32(e, g2);
    wrf32(e + 12, g1);

    p2_1 = rdf32(param_2 + 4);
    p2_0 = rdf32(param_2);
    p1_1 = rdf32(param_1 + 4);
    t1 = p2_1 * p2_0;
    p1_2 = rdf32(param_1 + 8);
    f8 = t1 - p1_1;
    p2_2 = rdf32(param_2 + 8);
    t2 = p2_2 * p2_0;
    prod = s * f8;
    x1 = p1_1 + prod;
    x6 = t2 - p1_2;
    x1 = x1 * g1;
    wrf32(e + 4, x1);
    prod2 = s * x6;
    x2 = p1_2 + prod2;
    x2 = x2 * g1;
    wrf32(e + 8, x2);

    /* fmov.s fr4,@r15 */
    wrf32(0x8cffdff0, s);

    /* jsr 0x8c074e3c with r4 = r14, r5 = r5, r6 = param_3, fr4 = s */
    args.r[0] = e;
    args.r[1] = param_r5;
    args.r[2] = param_3;
    args.r[3] = param_2;
    args.fr[0] = s;
    (void)tc_callf(0x8c074e3c, &args);

    /* after the call: r14 is the block pointer */
    e2 = sh4_r(14);
    wr32(e2, 0xe0000000u);
    e2 = e2 + 16;
    g3 = rdf32(0x8c0fc3b0);
    wrf32(e2, g3);

    /* pref @r14 sends the 32-byte block at blk (only a store-queue address does anything). The slots this
     * function did not store to (blk+20..blk+31) still hold the block sent 0x40 bytes earlier: copy them
     * from blk-0x40 to blk, word by word. */
    blk = e2 & 0xffffffe0u;
    if ((blk & 0xfc000000u) == 0xe0000000u) {
        wr32(blk + 20u, rd32(blk - 0x40u + 20u));
        wr32(blk + 24u, rd32(blk - 0x40u + 24u));
        wr32(blk + 28u, rd32(blk - 0x40u + 28u));
    }

    e2 = e2 + 16;
    sh4_set_r(14, e2);
}
