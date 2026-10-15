#include "tc_rt.h"

/* Builds the argument block for a call: r4..r7, fr4..fr7 as the original sets them,
 * fr8..fr11 unused, stack words read from the current frame at sp. */
static TcArgs make_args(u32 a0, u32 a1, u32 a2, u32 a3, f32 f4, f32 f5, f32 f6, f32 f7, u32 sp)
{
    TcArgs t;
    u32 i;
    t.r[0] = a0;
    t.r[1] = a1;
    t.r[2] = a2;
    t.r[3] = a3;
    t.fr[0] = f4;
    t.fr[1] = f5;
    t.fr[2] = f6;
    t.fr[3] = f7;
    t.fr[4] = 0.0f;
    t.fr[5] = 0.0f;
    t.fr[6] = 0.0f;
    t.fr[7] = 0.0f;
    for (i = 0u; i < 8u; i++) {
        t.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        t.rlo[i] = 0u;
    }
    return t;
}

u32 fn_8c07963c(s32 param_1, s32 param_2, s32 param_3, s32 param_4, s32 param_5)
{
    u32 fb = 0x8cffe000u - 32u;
    u32 r13 = (u32)param_1;
    s32 r7 = (param_4 > 0) ? param_4 : 1;
    s32 r4 = (param_5 > 0) ? param_5 : 1;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    TcArgs a;
    u32 n;
    u32 r11;
    u32 r12;
    u32 ret1;
    u32 n2;
    u32 t;
    u32 x;
    u32 rr;

    fr4 = 1.0f;
    fr4 = fr4 + fr4;
    fr0 = fr4;
    fr3 = (f32)param_2;
    fr7 = rdf32(0x8c0fcdf8u);
    fr5 = rdf32(0x8c07974cu);
    fr2 = rdf32(r13 + 0x3cu);
    fr3 = fr3 * fr7;
    fr2 = fr2 + fr0 * fr3;
    fr3 = (f32)param_3;
    fr2 = fr2 + fr5;
    wrf32(fb + 4u, fr2);
    fr6 = rdf32(0x8c0fcdfcu);
    fr2 = rdf32(r13 + 0x40u);
    fr3 = fr3 * fr6;
    fr2 = fr2 + fr0 * fr3;
    fr3 = (f32)r7;
    fr2 = fr2 + fr5;
    fr3 = fr3 * fr7;
    wrf32(fb + 0u, fr2);
    fr1 = rdf32(fb + 4u);
    fr1 = fr1 + fr0 * fr3;
    wrf32(fb + 8u, fr1);
    fr3 = (f32)r4;
    fr3 = fr3 * fr6;
    fr2 = fr2 + fr0 * fr3;
    wrf32(fb + 0xcu, fr2);

    n = rd32(r13 + 4u) + 1u;
    wr32(r13 + 4u, n);
    r11 = rd32(r13 + 0x20u);
    r12 = n * 0x54u;

    a = make_args(r12, (u32)param_2, (u32)param_3, (u32)r7, fr4, fr5, fr6, fr7, fb);
    ret1 = tc_call(0x8c04f0ccu, &a);
    wr32(r13 + 0x20u, ret1);

    a = make_args(ret1, r11, r12 - 0x54u, (u32)r7, fr4, fr5, fr6, fr7, fb);
    (void)tc_call(0x8c0681c4u, &a);

    a = make_args(r11, r11, r12 - 0x54u, (u32)r7, fr4, fr5, fr6, fr7, fb);
    (void)tc_call(0x8c04f102u, &a);

    n2 = rd32(r13 + 4u);
    t = rd32(r13 + 0x20u);
    x = n2 * 0x54u + t;
    rr = x - 0x54u;

    a = make_args(rr, 0x54u, r12 - 0x54u, (u32)r7, fr4, fr5, fr6, fr7, fb);
    (void)tc_call(0x8c04eed8u, &a);

    fr3 = rdf32(fb + 4u);
    wrf32(rr + 0u, fr3);
    fr3 = rdf32(fb + 0u);
    wrf32(rr + 4u, fr3);
    fr3 = rdf32(fb + 8u);
    wrf32(rr + 8u, fr3);
    fr3 = rdf32(fb + 0xcu);
    wrf32(rr + 0xcu, fr3);
    wr32(rr + 0x24u, 0u);
    wr32(rr + 0x50u, 0u);
    wr32(rr + 0x48u, 0u);
    wr32(rr + 0x18u, 4u);
    return rr;
}
