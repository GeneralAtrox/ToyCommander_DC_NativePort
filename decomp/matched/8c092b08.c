#include "tc_rt.h"

/* Builds the argument block for a call: r4..r7, fr (unused by these callees), s0..s1 stack words. */
static TcArgs mk_args(u32 a0, u32 a1, u32 a2, u32 a3, u32 s0, u32 s1)
{
    TcArgs t = {
        {a0, a1, a2, a3},
        {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
        {s0, s1, 0u, 0u, 0u, 0u, 0u, 0u},
        {0u, 0u, 0u, 0u}
    };
    return t;
}

u32 fn_8c092b08(u32 param_r4, u32 param_r5, f32 param_r6, u32 param_r7, u32 param_7, u32 param_8, u32 param_9, f32 param_fr4)
{
    /* Frame base: r15 after the prologue (entry 0x8cffe000 - 0x70). */
    const u32 F = 0x8cffdf90u;
    u32 r0, r2, r3, r4, r5, r6, r7, r10, r11, r13;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10;
    TcArgs a;

    /* Stack arguments are read from the guest stack at entry (as the original does). */
    (void)param_7;
    (void)param_8;
    (void)param_9;

    r10 = param_r4;
    wr32(F + 0x10u, param_r5);
    wrf32(F + 0x0cu, param_r6);
    wr32(F + 0x14u, param_r7);
    wrf32(F + 0x18u, param_fr4);
    r11 = rd32(F + 0x70u);
    r13 = rd32(F + 0x74u);
    r4 = rd32(F + 0x78u);

    /* 8c092b2e */
    r5 = r13;
    fr7 = rdf32(r5);
    r5 += 4u;
    r7 = F + 0x50u;
    fr8 = rdf32(r4);
    r4 += 4u;
    r6 = r7;
    fr6 = rdf32(r5);
    r5 += 4u;
    r6 = r6 + 8u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr8 = fr8 - fr7;
    fr4 = rdf32(r5);
    r5 = F;
    fr5 = rdf32(r4);
    fr9 = fr9 - fr6;
    r5 = F + 0x50u;
    r4 = F;
    fr5 = fr5 - fr4;
    wrf32(r6, fr5);
    r6 = r6 - 4u;
    wrf32(r6, fr9);
    wrf32(r7, fr8);
    a = mk_args(F + 0x50u, F + 0x50u, 0u, 0u, 0u, 0u);
    (void)tc_call(0x8c0612f4u, &a);

    /* 8c092b5a */
    r4 = F;
    r5 = r11;
    a = mk_args(F + 0x50u, r11, 0u, 0u, 0u, 0u);
    fr0 = tc_callf(0x8c0612ccu, &a);

    /* 8c092b64 */
    fr0 = (fr0 < 0.0f) ? -fr0 : fr0;
    fr3 = rdf32(0x8c092e40u);
    if (fr0 > fr3) {
        return 0u;
    }

    /* 8c092b72 */
    r5 = r11;
    r4 = F;
    fr6 = rdf32(r5);
    r5 += 4u;
    r4 = F + 0x50u;
    fr9 = rdf32(r4);
    r4 += 4u;
    r7 = F;
    fr7 = rdf32(r5);
    r5 += 4u;
    r7 = F + 0x44u;
    fr10 = rdf32(r4);
    r4 += 4u;
    r6 = r7;
    fr4 = rdf32(r5);
    r6 = F + 0x4cu;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    r5 = F;
    r5 = F + 0x44u;
    fr2 = fr5;
    fr5 = fr5 * fr6;
    fr2 = fr2 * fr7;
    fr8 = fr3;
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr9;
    fr4 = fr4 - fr10;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);

    /* 8c092b90 */
    r4 = F;
    fr6 = rdf32(r5);
    r5 += 4u;
    r4 = F + 0x50u;
    r7 = F;
    fr10 = rdf32(r4);
    r4 += 4u;
    r7 = F + 0x38u;
    fr7 = rdf32(r5);
    r5 += 4u;
    r6 = r7;
    fr9 = rdf32(r4);
    r4 += 4u;
    r6 = F + 0x40u;
    fr4 = rdf32(r5);
    r5 = F;
    fr3 = fr9;
    fr9 = fr9 * fr6;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    r5 = F + 0x38u;
    r4 = F;
    fr2 = fr5;
    fr5 = fr5 * fr6;
    fr2 = fr2 * fr7;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr7;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(r6, fr4);
    r6 = r6 - 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);

    /* 8c092bf2 */
    a = mk_args(F + 0x38u, F + 0x38u, 0u, 0u, 0u, 0u);
    (void)tc_call(0x8c0612f4u, &a);

    /* 8c092bf8 */
    a = mk_args(F + 0x38u, r11, 0u, 0u, 0u, 0u);
    fr0 = tc_callf(0x8c0612ccu, &a);

    /* 8c092c00 */
    r4 = r10;
    r5 = r13;
    r7 = F + 0x2cu;
    r6 = F + 0x34u;
    wrf32(F + 0x1cu, fr0);
    fr8 = rdf32(r4);
    r4 += 4u;
    fr6 = rdf32(r5);
    r5 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r5);
    r5 += 4u;
    fr8 = fr8 - fr6;
    fr5 = rdf32(r4);
    r4 = F;
    fr4 = rdf32(r5);
    fr9 = fr9 - fr7;
    r5 = r11;
    fr5 = fr5 - fr4;
    wrf32(r6, fr5);
    r6 = r6 - 4u;
    wrf32(r6, fr9);
    wrf32(r7, fr8);
    a = mk_args(F + 0x2cu, r11, 0u, 0u, 0u, 0u);
    fr0 = tc_callf(0x8c0612ccu, &a);

    /* 8c092c30 */
    fr4 = fr0;
    fr3 = rdf32(F + 0x1cu);
    fr4 = fr4 / fr3;
    wrf32(F, fr4);
    fr3 = rdf32(F + 0x18u);
    fr2 = fr4;
    fr4 = fr4 * fr2;
    fr2 = fr3;
    fr2 = fr2 * fr3;
    fr2 = fr2 - fr4;
    wrf32(F + 0x08u, fr2);

    /* 8c092c4c */
    fr1 = rdf32(0x8c092e44u);
    {
        f32 fabs2 = (fr2 < 0.0f) ? -fr2 : fr2;
        fr3 = 0.0f;                       /* delay slot of bf/s: always executed */
        if (fr1 > fabs2) {
            /* 8c092c58 */
            wrf32(F + 0x08u, 0.0f);
        }
    }

    /* 8c092c5e */
    fr2 = rdf32(F + 0x08u);
    if (fr3 > fr2) {
        return 0u;
    }

    /* 8c092c66 */
    a = mk_args(F + 0x44u, 0u, 0u, 0u, 0u, 0u);
    fr0 = tc_callf(0x8c0612e4u, &a);

    /* 8c092c6e */
    fr3 = rdf32(F + 0x08u);
    fr3 = fr3 / fr0;
    r7 = F + 0x38u;
    r5 = F + 0x4cu;
    fr3 = sh4_fsqrt_rm(fr3);
    wrf32(F + 0x04u, fr3);
    fr5 = rdf32(F + 0x44u);
    fr6 = rdf32(F + 0x48u);
    fr5 = fr5 * fr3;
    fr4 = rdf32(F + 0x4cu);
    r4 = r13;
    fr6 = fr6 * fr3;
    fr4 = fr4 * fr3;
    wrf32(F + 0x4cu, fr4);
    wrf32(F + 0x48u, fr6);
    wrf32(F + 0x44u, fr5);

    /* 8c092ca0 */
    fr8 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(F + 0x38u);
    fr9 = rdf32(r4);
    r4 += 4u;
    fr5 = rdf32(r4);
    fr6 = rdf32(F + 0x3cu);
    r4 = F;
    fr0 = rdf32(F);
    r4 = F + 0x38u;
    fr4 = rdf32(F + 0x40u);
    fr9 = fr0 * fr6 + fr9;
    fr5 = fr0 * fr4 + fr5;
    fr8 = fr0 * fr7 + fr8;
    wrf32(F + 0x40u, fr5);
    wrf32(F + 0x3cu, fr9);
    wrf32(F + 0x38u, fr8);

    /* 8c092cc8 */
    fr9 = rdf32(F + 0x38u);
    fr7 = rdf32(F + 0x44u);
    fr8 = rdf32(F + 0x3cu);
    fr6 = rdf32(F + 0x48u);
    fr9 = fr9 + fr7;
    fr5 = rdf32(F + 0x40u);
    fr4 = rdf32(F + 0x4cu);
    fr8 = fr8 + fr6;
    fr5 = fr5 + fr4;
    wrf32(F + 0x34u, fr5);
    wrf32(F + 0x30u, fr8);
    wrf32(F + 0x2cu, fr9);

    /* 8c092cf4 */
    fr6 = rdf32(F + 0x44u);
    fr8 = rdf32(F + 0x38u);
    fr7 = rdf32(F + 0x48u);
    fr9 = rdf32(F + 0x3cu);
    fr8 = fr8 - fr6;
    fr4 = rdf32(F + 0x4cu);
    fr5 = rdf32(F + 0x40u);
    fr9 = fr9 - fr7;
    fr5 = fr5 - fr4;
    wrf32(F + 0x28u, fr5);
    wrf32(F + 0x24u, fr9);
    wrf32(F + 0x20u, fr8);

    /* 8c092d14: push r11, push r7 arg, call 8c07f350 */
    wr32(F - 4u, r11);
    r2 = rd32(F + 0x14u);
    wr32(F - 8u, r2);
    r6 = rd32(F + 0x10u);
    r7 = rd32(F + 0x0cu);
    a = mk_args(F + 0x2cu, r10, r6, r7, r2, r11);
    r0 = tc_call(0x8c07f350u, &a);
    if (r0 != 0u) {
        return 1u;
    }

    /* 8c092d2a */
    wr32(F - 4u, r11);
    r3 = rd32(F + 0x14u);
    wr32(F - 8u, r3);
    r6 = rd32(F + 0x10u);
    r7 = rd32(F + 0x0cu);
    a = mk_args(F + 0x20u, r10, r6, r7, r3, r11);
    r0 = tc_call(0x8c07f350u, &a);
    if (r0 == 0u) {
        return 0u;
    }
    return 1u;
}
