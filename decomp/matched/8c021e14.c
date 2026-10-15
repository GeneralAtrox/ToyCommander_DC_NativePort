#include "tc_rt.h"

u32 fn_8c021e14(s32 param_1, u32 param_2, s32 param_3)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes 4 words and subtracts 0x70,
     * so the frame base is 0x8cffdf80. The entry values of r11-r13 and PR are not
     * visible through the runtime, so their saves are not modelled. */
    u32 sp = 0x8cffdf80u;
    u32 g;
    u32 tab;
    u32 iv10;
    u32 iv9;
    u32 q;
    u32 a;
    u32 b;
    u32 r4;
    TcArgs args1 = { 0 };
    TcArgs args2 = { 0 };
    TcArgs args3 = { 0 };
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    wr32(sp + 8u, param_2);
    if (param_1 == 0 || param_3 == 0) {
        return 0u;
    }

    r4 = (u32)param_1;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    g = rd32(0x8c0c78a0u);
    tab = rd32(g + 0x1c8u);
    iv10 = rd32(tab + ((r4 - 1u) << 2));
    if ((s32)rd32(rd32(iv10 + 0x100u)) < 5) {
        return 0u;
    }
    iv9 = rd32(tab + (((u32)param_3 - 1u) << 2));
    if ((s32)rd32(rd32(iv9 + 0x100u)) < 5) {
        return 0u;
    }

    q = rd32(g + 0xccu);
    wr32(q, rd32(q) + 1u);

    a = rd32(iv10 + 0x108u);
    wr32(sp + 4u, a);
    args1.r[0] = sp + 0xcu;
    args1.r[1] = a;
    args1.r[2] = rd32(sp + 8u);
    (void)tc_call(0x8c0113b8u, &args1);

    b = rd32(iv9 + 0x108u);
    fr6 = rdf32(sp + 0x30u);
    fr9 = rdf32(b + 0x24u);
    fr7 = rdf32(sp + 0x34u);
    fr8 = rdf32(b + 0x28u);
    fr9 = fr9 - fr6;
    fr4 = rdf32(sp + 0x38u);
    fr5 = rdf32(b + 0x2cu);
    fr8 = fr8 - fr7;
    fr5 = fr5 - fr4;
    wrf32(sp + 0x54u, fr5);
    wrf32(sp + 0x50u, fr8);
    wrf32(sp + 0x4cu, fr9);
    args2.r[0] = sp + 0x4cu;
    fr0 = tc_callf(0x8c0612e4u, &args2);

    fr3 = sh4_fsrra(fr0);
    fr7 = fr0;
    wrf32(sp, fr3);
    fr5 = rdf32(sp + 0x4cu);
    fr6 = rdf32(sp + 0x50u);
    fr4 = rdf32(sp + 0x54u);
    fr5 = fr5 * fr3;
    fr6 = fr6 * fr3;
    fr4 = fr4 * fr3;
    wrf32(sp + 0x54u, fr4);
    wrf32(sp + 0x50u, fr6);
    wrf32(sp + 0x4cu, fr5);
    wr32(sp + 0x3cu, iv10);
    wr32(sp + 0x40u, rd32(sp + 0x30u));
    wr32(sp + 0x44u, rd32(sp + 0x34u));
    wr32(sp + 0x48u, rd32(sp + 0x38u));
    fr3 = rdf32(sp);
    fr7 = fr7 * fr3;
    fr2 = fr7;
    wrf32(sp + 0x58u, fr7);
    wrf32(sp + 0x5cu, fr2);
    wr32(sp + 0x6cu, 0u);

    g = rd32(0x8c0c78a0u);
    q = rd32(g + 0xccu);
    wr32(q, rd32(q) + 1u);

    fr4 = rdf32(sp + 0x58u);

    wr32(sp - 4u, sp + 0x3cu);
    wr32(sp - 8u, 0x8c021cbau);
    wr32(sp - 12u, rd32(q + 0x44u));
    wr32(sp - 24u, rd32(sp + 0x4cu));
    wr32(sp - 20u, rd32(sp + 0x50u));
    wr32(sp - 16u, rd32(sp + 0x54u));
    wr32(sp - 36u, rd32(sp + 0x40u));
    wr32(sp - 32u, rd32(sp + 0x44u));
    wr32(sp - 28u, rd32(sp + 0x48u));

    args3.r[0] = q + 0xcu;
    args3.r[1] = q + 0x30u;
    args3.r[2] = rd32(q + 0x3cu);
    args3.r[3] = rd32(q + 0x40u);
    args3.fr[0] = fr4;
    args3.fr[1] = fr5;
    args3.fr[2] = fr6;
    args3.fr[3] = fr7;
    args3.s[0] = rd32(sp - 36u);
    args3.s[1] = rd32(sp - 32u);
    args3.s[2] = rd32(sp - 28u);
    args3.s[3] = rd32(sp - 24u);
    args3.s[4] = rd32(sp - 20u);
    args3.s[5] = rd32(sp - 16u);
    args3.s[6] = rd32(sp - 12u);
    args3.s[7] = rd32(sp - 8u);
    (void)tc_call(0x8c060808u, &args3);

    if (rd32(sp + 0x6cu) == iv9) {
        return 1u;
    }
    return 0u;
}
