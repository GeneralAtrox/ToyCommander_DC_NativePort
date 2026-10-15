#include "tc_rt.h"

static f32 call_e4(u32 a0)
{
    TcArgs a = {{a0, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    return tc_callf(0x8c0612e4u, &a);
}

static f32 call_cc(u32 a0, u32 a1)
{
    TcArgs a = {{a0, a1, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    return tc_callf(0x8c0612ccu, &a);
}

u32 fn_8c07f73c(u32 param_r4, f32 param_r5, u32 param_r6, u32 param_r7, u32 param_8, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    u32 sp = 0x8cffe000u - 0x70u;
    u32 r4, r5, r6, r7, r9, r10, r11, r12;
    u32 t;
    f32 fr0, fr1, fr2, fr3, fr4, fr5, fr6, fr7, fr8, fr9, fr10;

    r9 = param_8;
    r10 = param_r4;
    r12 = param_r7;
    r11 = param_r6;
    wrf32(sp + 0x4u, param_r5);
    wrf32(sp + 0x18u, param_fr4);
    wrf32(sp + 0x10u, param_fr5);
    wrf32(sp + 0x14u, param_fr6);

    r5 = r12;
    r4 = r9;
    r7 = sp + 0x4cu;
    fr7 = rdf32(r5); r5 += 4u;
    fr9 = rdf32(r4); r4 += 4u;
    fr6 = rdf32(r5); r5 += 4u;
    r6 = r7;
    fr8 = rdf32(r4); r4 += 4u;
    fr9 = fr9 - fr7;
    fr4 = rdf32(r5);
    r6 += 8u;
    fr5 = rdf32(r4);
    fr8 = fr8 - fr6;
    r5 = r11;
    r4 = sp;
    fr5 = fr5 - fr4;
    wrf32(r6, fr5);
    r6 -= 4u;
    wrf32(r6, fr8);
    wrf32(r7, fr9);

    fr6 = rdf32(r5); r5 += 4u;
    r4 = sp + 0x4cu;
    fr9 = rdf32(r4); r4 += 4u;
    r7 = sp + 0x1cu;
    fr7 = rdf32(r5); r5 += 4u;
    r6 = r7;
    fr10 = rdf32(r4); r4 += 4u;
    r6 += 8u;
    fr4 = rdf32(r5);
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    r4 = sp;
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
    r6 -= 4u;
    wrf32(r6, fr5);
    wrf32(r7, fr8);
    fr0 = call_e4(sp + 0x1cu);

    fr3 = rdf32(0x8c07f9a0u);
    if (fr3 > fr0) {
        /* 7d2 path: copy */
        t = rd32(r12);
        wr32(sp + 0x34u, t);
        t = rd32(r12 + 4u);
        wr32(sp + 0x38u, t);
        t = rd32(r12 + 8u);
        wr32(sp + 0x3cu, t);
        t = rd32(r9);
        wr32(sp + 0x28u, t);
        t = rd32(r9 + 4u);
        wr32(sp + 0x2cu, t);
        t = rd32(r9 + 8u);
        wr32(sp + 0x30u, t);
    } else {
        /* 7f4 path */
        r5 = sp + 0x1cu;
        r4 = sp + 0x4cu;
        fr6 = rdf32(r5); r5 += 4u;
        fr9 = rdf32(r4); r4 += 4u;
        r7 = sp + 0x1cu;
        fr7 = rdf32(r5); r5 += 4u;
        r6 = r7;
        fr10 = rdf32(r4); r4 += 4u;
        r6 = sp + 0x24u;
        fr4 = rdf32(r5);
        fr2 = fr10;
        fr10 = fr10 * fr6;
        fr2 = fr2 * fr4;
        fr5 = rdf32(r4);
        fr1 = fr5;
        fr5 = fr5 * fr6;
        fr1 = fr1 * fr7;
        fr8 = fr2;
        fr2 = fr9;
        fr9 = fr9 * fr7;
        fr2 = fr2 * fr4;
        fr8 = fr8 - fr1;
        fr4 = fr9;
        fr4 = fr4 - fr10;
        fr5 = fr5 - fr2;
        wrf32(r6, fr4);
        wrf32(sp + 0x20u, fr5);
        wrf32(r7, fr8);
        fr0 = call_e4(sp + 0x1cu);

        /* 83a block */
        fr0 = sh4_fsrra(fr0);
        r4 = sp + 0x1cu;
        r5 = sp + 0x3cu;
        fr3 = fr0;
        r6 = sp + 0x34u;
        r7 = sp + 0x34u;
        wrf32(sp, fr0);
        fr7 = rdf32(sp + 0x18u);
        fr6 = rdf32(r4); r4 += 4u;
        fr7 = fr7 * fr3;
        fr5 = rdf32(r4); r4 += 4u;
        fr4 = rdf32(r4);
        r4 = r12;
        fr6 = fr6 * fr7;
        fr4 = fr4 * fr7;
        fr5 = fr5 * fr7;
        wrf32(r5, fr4);
        r5 -= 4u;
        wrf32(r5, fr5);
        wrf32(sp + 0x34u, fr6);
        r5 = sp + 0x3cu;
        fr9 = rdf32(r4); r4 += 4u;
        fr6 = rdf32(r6); r6 += 4u;
        fr8 = rdf32(r4); r4 += 4u;
        fr7 = rdf32(r6); r6 += 4u;
        fr5 = rdf32(r4);
        fr4 = rdf32(r6);
        r4 = sp + 0x1cu;
        fr8 = fr8 - fr7;
        fr5 = fr5 - fr4;
        fr9 = fr9 - fr6;
        r6 = sp + 0x28u;
        wrf32(sp + 0x3cu, fr5);
        wrf32(sp + 0x38u, fr8);
        wrf32(sp + 0x34u, fr9);
        fr5 = rdf32(r4); r4 += 4u;
        r7 = sp + 0x28u;
        fr7 = rdf32(sp + 0x10u);
        fr3 = rdf32(sp);
        fr6 = rdf32(r4); r4 += 4u;
        fr7 = fr7 * fr3;
        fr4 = rdf32(r4);
        r4 = r9;
        fr4 = fr4 * fr7;
        fr6 = fr6 * fr7;
        fr5 = fr5 * fr7;
        wrf32(sp + 0x30u, fr4);
        wrf32(sp + 0x2cu, fr6);
        wrf32(sp + 0x28u, fr5);
        fr7 = rdf32(r6); r6 += 4u;
        fr8 = rdf32(r4); r4 += 4u;
        fr6 = rdf32(r6); r6 += 4u;
        fr9 = rdf32(r4); r4 += 4u;
        fr8 = fr8 - fr7;
        fr4 = rdf32(r6);
        fr5 = rdf32(r4);
        fr9 = fr9 - fr6;
        fr5 = fr5 - fr4;
        wrf32(sp + 0x30u, fr5);
        wrf32(sp + 0x2cu, fr9);
        wrf32(sp + 0x28u, fr8);
    }

    /* LAB_8d2 */
    fr0 = call_cc(sp + 0x34u, r11);
    wrf32(sp + 0x8u, fr0);
    fr0 = call_cc(sp + 0x28u, r11);
    wrf32(sp + 0xcu, fr0);
    r12 = sp + 0x40u;
    fr3 = rdf32(sp + 0x8u);
    if (fr3 > fr0) {
        t = rd32(sp + 0x34u);
        wr32(r12, t);
        t = rd32(sp + 0x38u);
        wr32(r12 + 4u, t);
        t = rd32(sp + 0x3cu);
        wr32(r12 + 8u, t);
        fr0 = call_cc(rd32(sp + 0x4u), r11);
        fr3 = rdf32(sp + 0x8u);
    } else {
        t = rd32(sp + 0x28u);
        wr32(r12, t);
        t = rd32(sp + 0x2cu);
        wr32(r12 + 4u, t);
        t = rd32(sp + 0x30u);
        wr32(r12 + 8u, t);
        fr0 = call_cc(rd32(sp + 0x4u), r11);
        fr3 = rdf32(sp + 0xcu);
    }

    /* 92e */
    fr4 = fr0;
    fr4 = fr4 - fr3;
    fr3 = 0.0f;
    if (fr4 > fr3) {
        fr2 = 1.0f;
        if (fr2 > fr4) {
            fr4 = 0.0f;
        }
        fr3 = 0.0f;
        if (fr4 > fr3) {
            fr2 = rdf32(0x8c0a0ee4u);
            wrf32(r10 + 0x18u, fr2);
            return 1u;
        }
    }

    /* LAB_952 */
    fr2 = rdf32(r10 + 0x18u);
    if (fr4 > fr2) {
        wrf32(r10 + 0x18u, fr4);
        r4 = r11;
        fr5 = rdf32(r4); r4 += 4u;
        fr7 = rdf32(sp + 0x14u);
        r6 = r10;
        fr6 = rdf32(r4); r4 += 4u;
        r6 += 0xcu;
        fr5 = fr5 * fr7;
        r5 = r6;
        fr4 = rdf32(r4);
        fr6 = fr6 * fr7;
        r5 += 8u;
        fr4 = fr4 * fr7;
        wrf32(r5, fr4);
        r5 -= 4u;
        wrf32(r5, fr6);
        wrf32(r6, fr5);
        t = rd32(r12);
        wr32(r10, t);
        t = rd32(r12 + 4u);
        wr32(r10 + 4u, t);
        t = rd32(r12 + 8u);
        wr32(r10 + 8u, t);
        return 0u;
    }
    return 0u;
}
