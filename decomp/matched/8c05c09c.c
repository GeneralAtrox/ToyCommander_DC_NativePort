#include "tc_rt.h"

s32 fn_8c05c09c(u32 param_1, s32 param_2, u32 param_3)
{
    /* r15 is 0x8cffe000 at entry; the frame base is 696 bytes below it
       (7 saved words plus 668 bytes of locals). */
    const u32 sp = 0x8cffdd48u;
    const u32 p2 = (u32)param_2;
    TcArgs a = {{0}, {0}, {0}};
    f32 fr0;
    f32 fr1;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    u32 angle;
    u32 k;
    u32 r10;
    u32 r13;

    wr32(sp + 4u, param_1);
    wr32(sp + 8u, param_3);
    wr32(sp + 0u, p2 + 4u);

    fr7 = rdf32(p2 + 4u);
    fr9 = rdf32(param_1 + 0x24u);
    fr6 = rdf32(p2 + 8u);
    fr8 = rdf32(param_1 + 0x28u);
    fr9 = fr9 + fr7;
    fr4 = rdf32(p2 + 0xcu);
    fr5 = rdf32(param_1 + 0x2cu);
    fr8 = fr8 + fr6;
    fr5 = fr5 + fr4;
    wrf32(sp + 0x28u, fr5);
    wrf32(sp + 0x24u, fr8);
    wrf32(sp + 0x20u, fr9);

    a.r[0] = 0x8c0fd58cu;
    (void)tc_callf(0x8c061498u, &a);

    a.r[0] = sp + 0x2cu;
    a.r[1] = sp + 0x20u;
    (void)tc_call(0x8c061bbcu, &a);

    a.r[0] = rd32(sp + 4u);
    (void)tc_call(0x8c061664u, &a);

    a.r[0] = sp + 0x278u;
    (void)tc_call(0x8c06141cu, &a);

    a.r[0] = sp + 0x278u;
    a.r[1] = sp + 0x38u;
    (void)tc_call(0x8c05bee8u, &a);

    fr3 = rdf32(sp + 0x280u);
    wrf32(sp + 0x14u, fr3);
    fr3 = rdf32(sp + 0x28cu);
    wrf32(sp + 0x18u, fr3);
    fr3 = rdf32(sp + 0x298u);
    wrf32(sp + 0x1cu, fr3);

    fr6 = rdf32(sp + 0x14u);
    fr5 = rdf32(sp + 0x18u);
    fr7 = rdf32(rd32(sp) + 0xcu);
    fr4 = rdf32(sp + 0x1cu);
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    fr6 = fr6 * fr7;
    wrf32(sp + 0x28u, fr4);
    wrf32(sp + 0x24u, fr5);
    wrf32(sp + 0x20u, fr6);
    fr9 = rdf32(sp + 0x2cu);
    fr5 = rdf32(sp + 0x20u);
    fr8 = rdf32(sp + 0x30u);
    fr7 = rdf32(sp + 0x24u);
    fr5 = fr5 + fr9;
    fr4 = rdf32(sp + 0x34u);
    fr6 = rdf32(sp + 0x28u);
    fr7 = fr7 + fr8;
    fr6 = fr6 + fr4;
    fr4 = 0.0f;
    r10 = sp + 0xf8u;
    wrf32(sp + 0x28u, fr6);
    wrf32(sp + 0x24u, fr7);
    wrf32(sp + 0x20u, fr5);

    a.r[0] = r10;
    a.r[1] = sp + 0x20u;
    a.r[2] = sp + 0x38u;
    a.fr[0] = fr4;
    (void)tc_call(0x8c05be7cu, &a);

    angle = 0x1000u;
    for (k = 1u; k < 9u; k = k + 1u) {
        sh4_fsca(angle, &fr0, &fr1);
        wrf32(sp + 0x10u, fr0);
        wrf32(sp + 0xcu, fr1);
        fr5 = rdf32(sp + 0xcu);
        fr6 = rdf32(rd32(sp) + 0xcu);
        fr4 = rdf32(sp + 0x10u);
        fr5 = fr5 * fr6;
        fr4 = fr4 * fr6;
        wrf32(sp + 0xcu, fr5);
        wrf32(sp + 0x10u, fr4);
        fr7 = rdf32(sp + 0xcu);
        fr5 = rdf32(sp + 0x14u);
        fr6 = rdf32(sp + 0x18u);
        fr5 = fr5 * fr7;
        fr4 = rdf32(sp + 0x1cu);
        fr6 = fr6 * fr7;
        fr4 = fr4 * fr7;
        wrf32(sp + 0x28u, fr4);
        wrf32(sp + 0x24u, fr6);
        wrf32(sp + 0x20u, fr5);
        fr8 = rdf32(sp + 0x2cu);
        fr6 = rdf32(sp + 0x20u);
        fr9 = rdf32(sp + 0x30u);
        fr5 = rdf32(sp + 0x24u);
        fr6 = fr6 + fr8;
        fr4 = rdf32(sp + 0x34u);
        fr7 = rdf32(sp + 0x28u);
        fr5 = fr5 + fr9;
        fr7 = fr7 + fr4;
        wrf32(sp + 0x28u, fr7);
        wrf32(sp + 0x24u, fr5);
        wrf32(sp + 0x20u, fr6);
        fr4 = rdf32(sp + 0x10u);

        r13 = (k & 1u) * 0xc0u + r10;
        a.r[0] = r13;
        a.r[1] = sp + 0x20u;
        a.r[2] = sp + 0x38u;
        a.fr[0] = fr4;
        (void)tc_call(0x8c05be7cu, &a);

        a.r[0] = r10 + ((k - 1u) & 1u) * 0xc0u;
        a.r[1] = r13;
        a.r[2] = rd32(sp + 8u);
        (void)tc_call(0x8c05be32u, &a);

        a.r[0] = r13;
        a.r[1] = rd32(sp + 8u);
        (void)tc_call(0x8c05bdd2u, &a);

        angle = angle + 0x1000u;
    }

    return (s32)(rd32(sp) + 0x10u);
}
