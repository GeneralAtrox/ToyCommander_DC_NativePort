#include "tc_rt.h"

void fn_8c07c83a(s32 param_1, u32 param_2, u32 param_3, s32 param_4, s32 param_5)
{
    u32 base;
    u32 r2;
    u32 r3;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    s32 q;

    (void)param_5;

    base = (u32)param_1;

    /* mov #0x60,r0 ; fldi1 fr4 ; fadd fr4,fr4 */
    fr4 = 1.0f;
    fr4 = fr4 + fr4;

    /* mov.l r5,@(0x2c,r4) ; mov.l r6,@(0x30,r4) ; mov.l r7,@(0x34,r4) */
    wr32(base + 0x2c, param_2);
    wr32(base + 0x30, param_3);
    wr32(base + 0x34, (u32)param_4);

    /* mov.l @r15,r3 ; mov.l r3,@(0x38,r4) */
    r3 = rd32(0x8cffe000u);
    wr32(base + 0x38, r3);

    /* mov.l @(0x60,r4),r2 ; and #-0x19 (0xffffffe7) ; mov.l r2,@(0x60,r4) */
    r2 = rd32(base + 0x60);
    r2 = r2 & 0xffffffe7u;
    wr32(base + 0x60, r2);

    /* first test: fr2 = [0x8c0fc430]; fr3 = [0x8c0fc5dc + 0x81c] * 2.0 ; fr2 / fr3 ; ftrc */
    fr2 = rdf32(0x8c0fc430u);
    fr3 = rdf32(0x8c0fc5dcu + 0x81cu);
    fr3 = fr3 * fr4;
    fr2 = fr2 / fr3;
    q = sh4_ftrc(fr2);
    r2 = (u32)q;

    /* cmp/eq r2,r7 ; bf */
    if (r2 == (u32)param_4) {
        /* mov #0x60,r0 ; mov.l @(r0,r4),r1 ; or #8 ; mov.l r1,@(r0,r4) */
        r2 = rd32(base + 0x60);
        r2 = r2 | 0x8u;
        wr32(base + 0x60, r2);
    }

    /* second test: fr3 = [0x8c0fc5dc + 0x820] * 2.0 ; fr2 = [0x8c0fc430 + 4] / fr3 ; ftrc */
    fr3 = rdf32(0x8c0fc5dcu + 0x820u);
    fr2 = rdf32(0x8c0fc430u + 0x4u);
    fr3 = fr3 * fr4;
    fr2 = fr2 / fr3;
    q = sh4_ftrc(fr2);
    r3 = (u32)q;

    /* mov.l @r15,r2 ; cmp/eq r3,r2 ; bf */
    r2 = rd32(0x8cffe000u);
    if (r3 == r2) {
        /* mov #0x60,r0 ; mov.l @(r0,r4),r2 ; or #0x10 ; mov.l r2,@(r0,r4) */
        r2 = rd32(base + 0x60);
        r2 = r2 | 0x10u;
        wr32(base + 0x60, r2);
    }
}
