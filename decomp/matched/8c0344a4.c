#include "tc_rt.h"

/* fsqrt FRm,FRn has no helper in tc_rt.h, so the C library sqrtf is used. */
f32 sqrtf(f32 x);

void fn_8c0344a4(s32 param_2, s32 param_3, s32 param_4)
{
    /* sp is r15 after the prologue: the base of the local frame at sp+0..sp+0x37. */
    u32 sp = 0x8cfff000u;
    u32 p = (u32)param_2;
    u32 q = (u32)param_3;
    u32 r3, r4, r5, r6;
    f32 fr0, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10;
    TcArgs a = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };

    if ((u32)param_4 != 0) {
        /* LAB_8c0345c4 */
        a.r[0] = q + 0x48;
        a.fr[0] = 0.0f;
        (void)tc_call(0x8c033eb0u, &a);
        a.r[0] = q + 0x60;
        a.fr[0] = 0.0f;
        (void)tc_call(0x8c033eb0u, &a);
        return;
    }

    /* LAB_8c0344b6 */
    r4 = rd32(p + 0x10c);
    r3 = r4 + 0xd8;
    fr3 = rdf32(r4 + 0xe4);
    wr32(sp + 0xc, r3);
    wrf32(sp, fr3);
    r4 = rd32(sp + 0xc);
    fr6 = rdf32(r4);
    r4 += 4;
    fr5 = rdf32(r4);
    r4 += 4;
    fr6 = fr6 * fr3;
    fr4 = rdf32(r4);
    fr5 = fr5 * fr3;
    fr4 = fr4 * fr3;
    wrf32(q + 0x50, fr4);
    wrf32(q + 0x4c, fr5);
    wrf32(q + 0x48, fr6);
    wrf32(q + 0x60, 0.0f);
    wrf32(q + 0x68, 0.0f);
    wrf32(q + 0x64, 0.0f);

    /* call 8c0612e4(r4 = q+0x54) */
    a.r[0] = q + 0x54;
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sqrtf(fr0);
    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    fr3 = fr0;
    wrf32(sp + 4, fr0);
    if (fr3 > fr4) {
        /* LAB_8c03450a */
        fr7 = fr4;
        fr7 = fr7 / fr3;
        r4 = q + 0x54;
        fr5 = rdf32(r4);
        r4 += 4;
        r6 = q + 0x54;
        fr6 = rdf32(r4);
        r4 += 4;
        r5 = r6 + 8;
        fr4 = rdf32(r4);
        fr4 = fr4 * fr7;
        fr5 = fr5 * fr7;
        fr6 = fr6 * fr7;
        wrf32(r5, fr4);
        r5 -= 4;
        wrf32(r5, fr6);
        wrf32(r6, fr5);
    }

    /* LAB_8c03452c */
    fr3 = 0.0f;
    fr2 = rdf32(sp + 4);
    if (fr2 > fr3) {
        /* LAB_8c034536 */
        r6 = q + 0x48;
        r5 = q + 0x54;
        r4 = r6;
        fr5 = rdf32(r4);
        r4 += 4;
        fr9 = rdf32(r5);
        r5 += 4;
        fr7 = rdf32(r4);
        r4 += 4;
        fr8 = rdf32(r5);
        r5 += 4;
        fr10 = rdf32(0x8c0345e8u);
        fr4 = rdf32(r5);
        fr6 = rdf32(r4);
        fr0 = fr10;
        fr7 = fr0 * fr8 + fr7;
        fr6 = fr0 * fr4 + fr6;
        fr5 = fr0 * fr9 + fr5;
        wrf32(r4, fr6);
        r4 -= 4;
        wrf32(r4, fr7);
        wrf32(r6, fr5);
    }

    /* LAB_8c03455e: call 8c0612e4(r4 = q+0x6c) */
    a.r[0] = q + 0x6c;
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sqrtf(fr0);
    wrf32(sp + 8, fr0);
    fr3 = rdf32(0x8c0345ecu);
    fr2 = fr0;
    if (fr2 > fr3) {
        /* LAB_8c034574 */
        fr4 = fr3;
        fr4 = fr4 / fr2;
        a.r[0] = q + 0x6c;
        a.r[1] = q + 0x6c;
        a.fr[0] = fr4;
        (void)tc_call(0x8c033ecc, &a);
        a.r[0] = sp + 0x14;
        a.r[1] = q + 0x24;
        (void)tc_call(0x8c063082u, &a);
        a.r[0] = q + 0x78;
        a.r[1] = sp + 0x14;
        a.r[2] = q + 0x6c;
        (void)tc_call(0x8c062d38u, &a);
    }

    /* LAB_8c03459e: call 8c0612e4(r4 = q+0x78) */
    a.r[0] = q + 0x78;
    fr0 = tc_callf(0x8c0612e4u, &a);
    fr0 = sqrtf(fr0);
    fr3 = 0.0f;
    fr2 = fr0;
    wrf32(sp + 0x10, fr0);
    if (fr2 > fr3) {
        /* LAB_8c0345b2 */
        fr4 = rdf32(0x8c0345e8u);
        a.r[0] = q + 0x60;
        a.r[1] = q + 0x78;
        a.fr[0] = fr4;
        (void)tc_call(0x8c033ecc, &a);
    }
}
