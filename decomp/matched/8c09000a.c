#include "tc_rt.h"

static TcArgs mk_args(u32 sp, u32 r4v,
                      f32 f4, f32 f5, f32 f6, f32 f7,
                      f32 f8, f32 f9, f32 f10, f32 f11)
{
    TcArgs a;
    u32 i;
    a.r[0] = r4v;
    a.r[1] = 0u;
    a.r[2] = 0u;
    a.r[3] = 0u;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    a.fr[4] = f8;
    a.fr[5] = f9;
    a.fr[6] = f10;
    a.fr[7] = f11;
    for (i = 0u; i < 8u; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0u; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

void fn_8c09000a(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    TcArgs a;
    f32 k1 = 0.5f;
    f32 k2 = -2.0f;
    f32 k3 = -3.0f;
    f32 k4 = 3.0f;
    f32 k5 = -4.0f;
    u32 sp = 0x8cffe000u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = param_r4;
    u32 r5 = param_r5;
    u32 r6 = 0u;
    u32 r7 = 0u;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = 0u;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 colA;
    u32 colB;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = 0.0f;
    f32 fr5 = 0.0f;
    f32 fr6 = 0.0f;
    f32 fr7 = 0.0f;
    f32 fr8 = 0.0f;
    f32 fr9 = 0.0f;
    f32 fr10 = 0.0f;
    f32 fr11 = 0.0f;

    /* prologue: saved registers (PR slot is not visible to us) */
    sp = sp - 4u; wr32(sp, sh4_r(13));
    sp = sp - 4u; wr32(sp, sh4_r(12));
    sp = sp - 4u; wr32(sp, sh4_r(11));
    sp = sp - 4u; wr32(sp, sh4_r(10));
    sp = sp - 4u; wr32(sp, sh4_r(9));
    sp = sp - 4u; wr32(sp, sh4_r(8));
    sp = sp - 4u;
    sp = sp - 0x54u;

    /* 0x8c09001c .. 0x8c090066 */
    r11 = 0xffu;
    wrf32(sp + 0x0cu, param_fr4);
    wrf32(sp + 0x10u, param_fr5);
    r7 = r5;
    wrf32(sp + 0x04u, param_fr6);
    r12 = r11;
    r7 = r7 >> 16;
    r12 = r12 - 0x1eu;
    r13 = r5;
    wrf32(sp + 0x08u, param_fr7);
    r9 = r7 & 0xffu;
    r13 = r13 >> 8;
    r6 = r5;
    if ((s32)r9 >= (s32)r12) {
        wr8(sp + 0x4cu, (u8)r11);
    } else {
        r3 = r7 + 0x1eu;
        wr8(sp + 0x4cu, (u8)r3);
    }
    r10 = r13 & 0xffu;
    if ((s32)r10 >= (s32)r12) {
        wr8(sp + 0x50u, (u8)r11);
    } else {
        r2 = r13 + 0x1eu;
        wr8(sp + 0x50u, (u8)r2);
    }
    r3 = r6 & 0xffu;
    wr32(sp + 0x48u, r3);
    if ((s32)r3 >= (s32)r12) {
        r8 = r11;
    } else {
        r8 = r6 + 0x1eu;
    }

    /* 0x8c090074 .. 0x8c0900a6 */
    r3 = 0x32u;
    r11 = 0xceu;
    r12 = 0u;
    if ((s32)r9 > (s32)r3) {
        r9 = r7 + r11;
    } else {
        r9 = r12;
    }
    r3 = 0x32u;
    if ((s32)r10 > (s32)r3) {
        r10 = r13 + r11;
    } else {
        r10 = r12;
    }
    r2 = rd32(sp + 0x48u);
    if ((s32)r2 > (s32)r3) {
        r7 = r6 + r11;
    } else {
        r7 = r12;
    }

    /* 0x8c0900b6 .. 0x8c0900e6: colour words and swap */
    r11 = r5;
    r5 = 0xff000000u;
    colA = 0xff000000u
         | (((u32)rd8(sp + 0x4cu)) << 16)
         | (((u32)rd8(sp + 0x50u)) << 8)
         | (r8 & 0xffu);
    colB = 0xff000000u
         | ((r9 & 0xffu) << 16)
         | ((r10 & 0xffu) << 8)
         | (r7 & 0xffu);
    if ((r4 & 1u) != 0u) {
        r5 = colA;
        r12 = colB;
        r13 = colA;
    } else {
        r12 = colA;
        r13 = colB;
    }

    /* 0x8c0900ee .. 0x8c090196: float arithmetic into frame */
    fr4 = 1.0f;
    fr3 = rdf32(sp + 0x0cu);
    fr3 = fr3 + fr4;
    wrf32(sp + 0x0cu, fr3);
    fr2 = rdf32(sp + 0x10u);
    fr2 = fr2 + fr4;
    wrf32(sp + 0x10u, fr2);
    fr1 = rdf32(sp + 0x04u);
    fr1 = fr1 - fr4;
    wrf32(sp + 0x04u, fr1);
    fr3 = rdf32(sp + 0x08u);
    fr3 = fr3 - fr4;
    wrf32(sp + 0x08u, fr3);
    fr5 = k1;
    fr10 = rdf32(sp + 0x0cu);
    fr1 = fr1 - fr10;
    fr4 = fr1;
    fr4 = fr4 * fr5;
    fr2 = fr4;
    fr2 = fr2 + fr10;
    wrf32(sp + 0x24u, fr2);
    fr11 = fr3;
    fr9 = rdf32(sp + 0x10u);
    fr0 = fr5;
    fr3 = fr3 - fr9;
    fr2 = fr9;
    fr7 = 1.0f;
    fr7 = fr7 + fr7;
    r4 = r4 & 0x3cu;
    fr2 = fr2 + fr0 * fr3;
    wrf32(sp + 0x00u, fr2);
    fr8 = k2;
    fr6 = k3;
    fr3 = fr11;
    fr3 = fr3 + fr8;
    fr2 = fr10;
    fr2 = fr2 + fr7;
    fr5 = k4;
    wrf32(sp + 0x2cu, fr3);
    wrf32(sp + 0x30u, fr2);
    fr1 = rdf32(sp + 0x04u);
    fr3 = fr9;
    fr1 = fr1 + fr8;
    wrf32(sp + 0x34u, fr1);
    fr3 = fr3 + fr7;
    wrf32(sp + 0x28u, fr3);
    fr2 = rdf32(sp + 0x04u);
    fr3 = fr9;
    fr3 = fr3 + fr5;
    fr2 = fr2 + fr6;
    wrf32(sp + 0x1cu, fr2);
    fr2 = fr11;
    fr2 = fr2 + fr6;
    wrf32(sp + 0x20u, fr3);
    fr3 = fr10;
    fr3 = fr3 + fr5;
    wrf32(sp + 0x14u, fr2);
    wrf32(sp + 0x18u, fr3);

    /* dispatch on r4 & 0x3c */
    if (r4 == 0x08u) {
        /* 0x8c0901ce */
        fr7 = rdf32(sp + 0x00u);
        fr9 = rdf32(sp + 0x2cu);
        fr8 = rdf32(sp + 0x30u);
        fr5 = rdf32(sp + 0x28u);
        r4 = r11;
        fr6 = fr1;
        fr4 = fr8;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ffcau, &a);
        fr3 = rdf32(sp + 0x00u);
        r4 = r12;
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x08u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x08u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x28u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr11 = rdf32(sp + 0x20u);
        fr10 = rdf32(sp + 0x1cu);
        fr9 = rdf32(sp + 0x30u);
        fr8 = rdf32(sp + 0x40u);
        fr7 = rdf32(sp + 0x18u);
        fr5 = rdf32(sp + 0x24u);
        fr6 = fr10;
        fr4 = fr8;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08fd64u, &a);
        sp = sp + 0x10u;
        fr11 = rdf32(sp + 0x00u);
        fr10 = rdf32(sp + 0x04u);
        fr3 = k5;
        fr7 = rdf32(sp + 0x14u);
        fr8 = fr10;
        fr8 = fr8 + fr3;
        fr6 = rdf32(sp + 0x30u);
        fr5 = rdf32(sp + 0x08u);
        fr9 = fr11;
        r4 = r13;
        fr4 = rdf32(sp + 0x0cu);
        sp = 0x8cffe000u;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ff2cu, &a);
        return;
    } else if (r4 == 0x18u) {
        /* 0x8c090240 */
        r4 = r11;
        fr2 = rdf32(sp + 0x04u);
        fr2 = fr2 - fr4;
        wrf32(sp + 0x3cu, fr2);
        fr9 = rdf32(sp + 0x14u);
        fr7 = rdf32(sp + 0x20u);
        fr6 = rdf32(sp + 0x1cu);
        fr5 = rdf32(sp + 0x00u);
        fr8 = fr2;
        fr4 = rdf32(sp + 0x18u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ffcau, &a);
        r4 = r12;
        fr3 = rdf32(sp + 0x14u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x40u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x10u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x48u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr11 = rdf32(sp + 0x10u);
        fr10 = rdf32(sp + 0x28u);
        fr8 = rdf32(sp + 0x1cu);
        fr7 = rdf32(sp + 0x30u);
        fr6 = rdf32(sp + 0x2cu);
        fr5 = rdf32(sp + 0x20u);
        fr9 = fr11;
        fr4 = rdf32(sp + 0x14u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08fd64u, &a);
        sp = sp + 0x10u;
        fr11 = rdf32(sp + 0x20u);
        fr10 = rdf32(sp + 0x1cu);
        fr9 = rdf32(sp + 0x14u);
        fr8 = rdf32(sp + 0x3cu);
        fr7 = rdf32(sp + 0x08u);
        fr5 = rdf32(sp + 0x10u);
        fr6 = fr8;
        r4 = r13;
        fr4 = rdf32(sp + 0x04u);
        sp = 0x8cffe000u;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ff2cu, &a);
        return;
    } else if (r4 == 0x28u) {
        /* 0x8c0902c0 */
        r4 = r11;
        fr2 = rdf32(sp + 0x04u);
        fr2 = fr2 - fr4;
        wrf32(sp + 0x40u, fr2);
        fr9 = rdf32(sp + 0x14u);
        fr8 = rdf32(sp + 0x1cu);
        fr5 = rdf32(sp + 0x00u);
        fr7 = rdf32(sp + 0x28u);
        fr6 = fr2;
        fr4 = rdf32(sp + 0x18u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ffcau, &a);
        fr3 = rdf32(sp + 0x00u);
        r4 = r13;
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x10u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x08u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x24u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr11 = rdf32(sp + 0x18u);
        fr10 = rdf32(sp + 0x14u);
        fr9 = rdf32(sp + 0x24u);
        fr8 = rdf32(sp + 0x2cu);
        fr7 = rdf32(sp + 0x20u);
        fr6 = rdf32(sp + 0x50u);
        fr5 = rdf32(sp + 0x30u);
        fr4 = fr6;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08fd64u, &a);
        sp = sp + 0x10u;
        fr11 = rdf32(sp + 0x00u);
        fr10 = rdf32(sp + 0x0cu);
        fr8 = rdf32(sp + 0x18u);
        fr7 = rdf32(sp + 0x20u);
        fr6 = rdf32(sp + 0x40u);
        fr5 = rdf32(sp + 0x10u);
        r4 = r12;
        fr9 = fr11;
        fr4 = fr6;
        sp = 0x8cffe000u;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ff2cu, &a);
        return;
    } else if (r4 == 0x20u) {
        /* 0x8c090354 */
        fr9 = rdf32(sp + 0x2cu);
        r4 = r11;
        fr8 = rdf32(sp + 0x24u);
        fr7 = rdf32(sp + 0x28u);
        fr6 = fr1;
        fr5 = fr7;
        fr4 = rdf32(sp + 0x30u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ffcau, &a);
        fr3 = rdf32(sp + 0x10u);
        r4 = r12;
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x08u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x30u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x28u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr11 = rdf32(sp + 0x20u);
        fr10 = rdf32(sp + 0x1cu);
        fr9 = rdf32(sp + 0x38u);
        fr8 = rdf32(sp + 0x28u);
        fr7 = rdf32(sp + 0x18u);
        fr6 = rdf32(sp + 0x34u);
        fr5 = rdf32(sp + 0x24u);
        fr4 = fr6;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08fd64u, &a);
        sp = sp + 0x10u;
        r4 = r13;
        fr11 = rdf32(sp + 0x28u);
        fr10 = rdf32(sp + 0x1cu);
        fr9 = rdf32(sp + 0x14u);
        fr8 = rdf32(sp + 0x24u);
        fr7 = rdf32(sp + 0x08u);
        fr5 = rdf32(sp + 0x10u);
        fr6 = fr8;
        fr4 = rdf32(sp + 0x04u);
        sp = 0x8cffe000u;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ff2cu, &a);
        return;
    } else if (r4 == 0x10u) {
        /* 0x8c0903ca */
        r4 = r11;
        fr9 = rdf32(sp + 0x2cu);
        fr8 = rdf32(sp + 0x30u);
        fr5 = rdf32(sp + 0x28u);
        fr7 = fr9;
        fr6 = fr1;
        fr4 = rdf32(sp + 0x24u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ffcau, &a);
        fr11 = rdf32(sp + 0x2cu);
        r4 = r12;
        fr10 = rdf32(sp + 0x18u);
        fr9 = rdf32(sp + 0x20u);
        fr8 = rdf32(sp + 0x24u);
        fr7 = rdf32(sp + 0x10u);
        fr5 = rdf32(sp + 0x08u);
        fr6 = fr8;
        fr4 = rdf32(sp + 0x0cu);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ff2cu, &a);
        fr3 = rdf32(sp + 0x08u);
        r4 = r13;
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x10u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x34u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x24u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr11 = rdf32(sp + 0x18u);
        fr10 = rdf32(sp + 0x14u);
        fr9 = rdf32(sp + 0x3cu);
        fr8 = rdf32(sp + 0x2cu);
        fr7 = rdf32(sp + 0x20u);
        fr6 = rdf32(sp + 0x34u);
        fr5 = rdf32(sp + 0x30u);
        fr4 = fr6;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08fd64u, &a);
        return;
    } else if (r4 == 0x14u) {
        /* 0x8c09043e */
        r4 = r11;
        fr2 = rdf32(sp + 0x04u);
        fr2 = fr2 - fr4;
        wrf32(sp + 0x38u, fr2);
        fr9 = rdf32(sp + 0x14u);
        fr6 = rdf32(sp + 0x1cu);
        fr5 = rdf32(sp + 0x20u);
        fr7 = rdf32(sp + 0x00u);
        fr8 = fr2;
        fr4 = rdf32(sp + 0x18u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ffcau, &a);
        fr3 = rdf32(sp + 0x14u);
        r4 = r12;
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x3cu);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x10u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x44u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr11 = rdf32(sp + 0x30u);
        fr10 = rdf32(sp + 0x28u);
        fr9 = rdf32(sp + 0x20u);
        fr8 = rdf32(sp + 0x1cu);
        fr7 = rdf32(sp + 0x10u);
        fr6 = rdf32(sp + 0x2cu);
        fr5 = fr7;
        fr4 = rdf32(sp + 0x14u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08fd64u, &a);
        sp = sp + 0x10u;
        fr7 = rdf32(sp + 0x00u);
        fr11 = rdf32(sp + 0x14u);
        fr10 = rdf32(sp + 0x38u);
        fr9 = rdf32(sp + 0x08u);
        fr6 = rdf32(sp + 0x04u);
        fr5 = fr7;
        r4 = r13;
        fr8 = fr10;
        fr4 = rdf32(sp + 0x1cu);
        sp = 0x8cffe000u;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ff2cu, &a);
        return;
    } else if (r4 == 0x24u) {
        /* 0x8c0904ba */
        r4 = r11;
        fr2 = rdf32(sp + 0x04u);
        fr2 = fr2 - fr4;
        wrf32(sp + 0x44u, fr2);
        fr9 = rdf32(sp + 0x14u);
        fr8 = rdf32(sp + 0x18u);
        fr6 = rdf32(sp + 0x1cu);
        fr5 = rdf32(sp + 0x20u);
        fr7 = rdf32(sp + 0x00u);
        fr4 = fr2;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ffcau, &a);
        fr3 = rdf32(sp + 0x00u);
        r4 = r12;
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x08u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x08u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x28u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr11 = rdf32(sp + 0x20u);
        fr10 = rdf32(sp + 0x54u);
        fr9 = rdf32(sp + 0x30u);
        fr7 = rdf32(sp + 0x18u);
        fr6 = rdf32(sp + 0x1cu);
        fr5 = rdf32(sp + 0x24u);
        fr8 = fr10;
        fr4 = rdf32(sp + 0x28u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08fd64u, &a);
        sp = sp + 0x10u;
        fr7 = rdf32(sp + 0x00u);
        fr11 = rdf32(sp + 0x14u);
        fr10 = rdf32(sp + 0x18u);
        fr9 = rdf32(sp + 0x08u);
        fr8 = rdf32(sp + 0x0cu);
        fr6 = rdf32(sp + 0x04u);
        fr4 = rdf32(sp + 0x1cu);
        r4 = r13;
        fr5 = fr7;
        sp = 0x8cffe000u;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ff2cu, &a);
        return;
    } else {
        /* 0x8c090546 default */
        fr6 = fr1;
        fr9 = rdf32(sp + 0x2cu);
        wrf32(sp + 0x34u, fr1);
        fr7 = rdf32(sp + 0x28u);
        fr5 = rdf32(sp + 0x00u);
        r4 = r11;
        fr8 = fr1;
        fr4 = rdf32(sp + 0x30u);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ffcau, &a);
        fr11 = rdf32(sp + 0x00u);
        fr10 = rdf32(sp + 0x18u);
        fr9 = rdf32(sp + 0x20u);
        fr8 = rdf32(sp + 0x34u);
        fr7 = rdf32(sp + 0x10u);
        fr6 = rdf32(sp + 0x04u);
        fr5 = fr11;
        r4 = r12;
        fr4 = rdf32(sp + 0x0cu);
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08ff2cu, &a);
        fr3 = rdf32(sp + 0x00u);
        r4 = r13;
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x10u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x08u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr3 = rdf32(sp + 0x24u);
        sp = sp - 4u; wrf32(sp, fr3);
        fr11 = rdf32(sp + 0x18u);
        fr10 = rdf32(sp + 0x14u);
        fr9 = rdf32(sp + 0x24u);
        fr8 = rdf32(sp + 0x44u);
        fr7 = rdf32(sp + 0x20u);
        fr5 = rdf32(sp + 0x30u);
        fr4 = fr8;
        fr6 = fr10;
        a = mk_args(sp, r4, fr4, fr5, fr6, fr7, fr8, fr9, fr10, fr11);
        (void)tc_call(0x8c08fd64u, &a);
        return;
    }
}
