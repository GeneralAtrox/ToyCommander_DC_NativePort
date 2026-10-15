#include "tc_rt.h"

void fn_8c0495b0(s32 param_2, s32 param_3, s32 param_4, u32 param_5, u32 param_6)
{
    u32 r12 = (u32)param_3;
    u32 r11 = (u32)param_4;
    u32 slot = param_5;
    u32 p;
    u32 r10;
    f32 ax;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fu;
    f32 fy;
    TcArgs a;
    /* Literal-pool floats (values not annotated in asm.txt). */
    const f32 c674 = 0.1f;
    const f32 c678 = 100.0f;
    const f32 c67c = 0.0f;
    const f32 c680 = 0.5f;
    const f32 c688 = 0.0f;
    const f32 two32 = 4294967296.0f;

    if (rd32(0x8c0a72fc) != 0) {
        return;
    }
    if (!(rd32(r12 + 100) & 1) && !(rd32(r11 + 100) & 1)) {
        return;
    }

    a.r[0] = slot;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 0.0f;
    a.fr[1] = 0.0f;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    (void)tc_call(0x8c063588, &a);

    a.r[0] = param_6;
    (void)tc_call(0x8c063606, &a);

    a.r[0] = (u32)param_2 + 12u;
    fr3 = tc_callf(0x8c061270, &a);

    ax = (fr3 < 0.0f) ? -fr3 : fr3;
    if (c674 > ax) {
        return;
    }

    fr4 = ax;
    fr3 = 1.0f;
    if (fr4 > fr3) {
        fr4 = fr3;
    }

    fr5 = fr4;
    fr3 = c678;
    fr5 = fr5 * fr3;
    if (fr5 > c67c) {
        fr3 = fr5 + c680;
    } else {
        fr3 = fr5;
    }

    s32 iv = sh4_ftrc(fr3);
    fu = (f32)iv;
    if (iv < 0) {
        fu = fu + two32;
    }

    a.r[0] = 0;
    a.r[1] = 0;
    a.r[2] = 0;
    a.r[3] = 0;
    a.fr[0] = 1.0f;
    a.fr[1] = c688;
    a.fr[2] = c678;
    a.fr[3] = fu;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    fy = tc_callf(0x8c04f16c, &a);

    fr4 = fy;
    if (fy > c67c) {
        fr3 = fr4 + c680;
    } else {
        fr3 = fr4;
    }
    r10 = (u32)sh4_ftrc(fr3);

    if (rd32(r12 + 100) & 1) {
        p = rd32(r12 + 268);
        slot = rd32(p + 320);
        if (rd32(p + 344) != 0) {
            return;
        }
        a.r[0] = rd32(slot + 532);
        a.r[1] = r10;
        a.r[2] = 0x14;
        a.r[3] = 0x4b;
        (void)tc_call(0x8c066cb8, &a);
    }

    if (!(rd32(r11 + 100) & 1)) {
        return;
    }
    p = rd32(r11 + 268);
    slot = rd32(p + 320);
    if (rd32(p + 344) != 0) {
        return;
    }
    a.r[0] = rd32(slot + 532);
    a.r[1] = r10;
    a.r[2] = 0x14;
    a.r[3] = 0x4b;
    (void)tc_call(0x8c066cb8, &a);
}
