#include "tc_rt.h"

void fn_8c08f1f2(u32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    /* sp = r15 after the prologue (entry r15 0x8cffe000, 7 pushes, add -0xa4). */
    const u32 sp = 0x8cffdf40u;
    const u32 gl = 0x8c0a77a0u;
    const u32 r14 = sh4_r(14);
    const f32 k1 = -2.0f; /* literal at 0x8c08f2f8 (not annotated in asm) */
    const f32 k2 = 3.0f;  /* literal at 0x8c08f2fc (not annotated in asm) */
    TcArgs ca = {0};
    u32 c, e, a7, r11part, b90, b8c, b88, b84, b20, r9v, r10v, r9, r10;
    f32 fr1, fr2, fr3, fr4, fr5, fr6, fr7, g;

    /* prologue: save r13..r8 (PR not modelled) */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));

    wrf32(sp + 0x10u, param_fr4);
    wrf32(sp + 0x14u, param_fr5);
    wrf32(sp + 0x18u, param_fr6);
    wrf32(sp + 0x1cu, param_fr7);

    a7 = (param_r5 >> 16) & 0xffu;
    c = (param_r5 >> 8) & 0xffu;
    e = param_r5 & 0xffu;

    if (a7 >= 225u) {
        wr8(sp + 0x90u, 0xffu);
    } else {
        wr8(sp + 0x90u, (u8)(a7 + 30u));
    }
    if (c >= 225u) {
        wr8(sp + 0x8cu, 0xffu);
    } else {
        wr8(sp + 0x8cu, (u8)(c + 30u));
    }
    wr32(sp + 0x20u, e);
    if (e >= 225u) {
        wr8(sp + 0x88u, 0xffu);
    } else {
        wr8(sp + 0x88u, (u8)(param_r5 + 30u));
    }
    if (a7 > 50u) {
        wr8(sp + 0x84u, (u8)(a7 + 206u));
    } else {
        wr8(sp + 0x84u, 0u);
    }
    if (e > 50u) {
        wr8(sp + 0x20u, (u8)(param_r5 + 206u));
    } else {
        wr8(sp + 0x20u, 0u);
    }
    if (c > 50u) {
        r11part = ((c + 206u) & 0xffu) << 8;
    } else {
        r11part = 0u;
    }

    fr7 = k1;
    fr6 = k2;
    fr3 = rdf32(sp + 0x1cu);
    fr3 = fr3 + fr7;
    wrf32(sp + 0x04u, fr3);
    fr2 = rdf32(sp + 0x18u);
    fr2 = fr2 + fr7;
    wrf32(sp + 0x00u, fr2);
    fr5 = rdf32(sp + 0x14u);
    fr5 = fr5 + fr6;
    fr4 = rdf32(sp + 0x10u);
    fr4 = fr4 + fr6;

    ca.fr[0] = fr4;
    ca.fr[1] = fr5;
    ca.fr[2] = fr2;
    ca.fr[3] = fr3;
    sh4_set_r(14, r14);
    if ((param_r4 & 0x80000u) == 0u) {
        ca.r[0] = param_r5;
        (void)tc_call(0x8c0512d0u, &ca);
    } else {
        ca.r[0] = 0xff000000u;
        ca.r[1] = 0xff000000u;
        ca.r[2] = param_r5;
        ca.r[3] = param_r5;
        (void)tc_call(0x8c051556u, &ca);
    }

    b90 = rd8(sp + 0x90u);
    b8c = rd8(sp + 0x8cu);
    b88 = rd8(sp + 0x88u);
    b84 = rd8(sp + 0x84u);
    b20 = rd8(sp + 0x20u);
    r9v = ((u32)b90 << 16) | ((u32)b8c << 8) | (u32)b88 | 0xff000000u;
    r10v = ((u32)b84 << 16) | r11part | (u32)b20 | 0xff000000u;
    if ((param_r4 & 1u) != 0u) {
        r9 = r10v;
        r10 = r9v;
    } else {
        r9 = r9v;
        r10 = r10v;
    }

    /* call 1 setup */
    fr4 = 1.0f;
    fr3 = rdf32(sp + 0x10u);
    fr3 = fr3 + fr4;
    wrf32(sp + 0x10u, fr3);
    fr2 = rdf32(sp + 0x14u);
    fr2 = fr2 + fr4;
    wrf32(sp + 0x14u, fr2);
    g = rdf32(gl);
    wrf32(sp + 0x38u, g);
    fr1 = 1.0f;
    fr1 = fr1 + fr1;
    fr3 = fr3 + fr1;
    wrf32(sp + 0x0cu, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x0cu);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x04u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x38u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r9;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 2 setup */
    g = rdf32(gl);
    wrf32(sp + 0x68u, g);
    fr3 = rdf32(sp + 0x1cu);
    wrf32(sp + 0x40u, fr3);
    fr3 = rdf32(sp + 0x10u);
    wrf32(sp + 0x5cu, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x5cu);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x40u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x68u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r9;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 3 setup */
    g = rdf32(gl);
    wrf32(sp + 0x64u, g);
    fr3 = 1.0f;
    fr3 = fr3 + fr3;
    fr2 = rdf32(sp + 0x14u);
    fr2 = fr2 + fr3;
    wrf32(sp + 0x08u, fr2);
    fr2 = 0.0f;
    wrf32(sp + 0x94u, fr2);
    fr1 = rdf32(sp + 0x0cu);
    wrf32(sp + 0x98u, fr1);
    fr2 = rdf32(sp + 0x08u);
    wrf32(sp + 0x9cu, fr2);
    fr2 = rdf32(sp + 0x64u);
    wrf32(sp + 0xa0u, fr2);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r9;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 4 setup */
    g = rdf32(gl);
    wrf32(sp + 0x50u, g);
    fr3 = rdf32(sp + 0x14u);
    wrf32(sp + 0x44u, fr3);
    fr3 = rdf32(sp + 0x10u);
    wrf32(sp + 0x3cu, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x3cu);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x44u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x50u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r9;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 5 setup */
    g = rdf32(gl);
    wrf32(sp + 0x24u, g);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x00u);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x08u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x24u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r9;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 6 setup (no r11 reload: r6 = 0xf0000000) */
    g = rdf32(gl);
    wrf32(sp + 0x2cu, g);
    fr3 = rdf32(sp + 0x14u);
    wrf32(sp + 0x30u, fr3);
    fr3 = rdf32(sp + 0x18u);
    wrf32(sp + 0x34u, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x34u);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x30u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x2cu);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r9;
    ca.r[2] = 0xf0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 7 setup */
    g = rdf32(gl);
    wrf32(sp + 0x54u, g);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x00u);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x08u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x54u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r10;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 8 setup */
    g = rdf32(gl);
    wrf32(sp + 0x70u, g);
    fr3 = rdf32(sp + 0x14u);
    wrf32(sp + 0x74u, fr3);
    fr3 = rdf32(sp + 0x18u);
    wrf32(sp + 0x78u, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x78u);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x74u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x70u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r10;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 9 setup */
    g = rdf32(gl);
    wrf32(sp + 0x28u, g);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x00u);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x04u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x28u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r10;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 10 setup */
    g = rdf32(gl);
    wrf32(sp + 0x48u, g);
    fr3 = rdf32(sp + 0x1cu);
    wrf32(sp + 0x4cu, fr3);
    fr3 = rdf32(sp + 0x18u);
    wrf32(sp + 0x58u, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x58u);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x4cu);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x48u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r10;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 11 setup */
    g = rdf32(gl);
    wrf32(sp + 0x60u, g);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x0cu);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x04u);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x60u);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r10;
    ca.r[2] = 0xe0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);

    /* call 12 setup (r6 = 0xf0000000) */
    g = rdf32(gl);
    wrf32(sp + 0x6cu, g);
    fr3 = rdf32(sp + 0x1cu);
    wrf32(sp + 0x7cu, fr3);
    fr3 = rdf32(sp + 0x10u);
    wrf32(sp + 0x80u, fr3);
    fr3 = 0.0f;
    wrf32(sp + 0x94u, fr3);
    fr2 = rdf32(sp + 0x80u);
    wrf32(sp + 0x98u, fr2);
    fr3 = rdf32(sp + 0x7cu);
    wrf32(sp + 0x9cu, fr3);
    fr3 = rdf32(sp + 0x6cu);
    wrf32(sp + 0xa0u, fr3);
    ca.r[0] = sp + 0x94u;
    ca.r[1] = r10;
    ca.r[2] = 0xf0000000u;
    sh4_set_r(14, r14);
    (void)tc_call(0x8c058360u, &ca);
}
