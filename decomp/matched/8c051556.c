#include "tc_rt.h"

static TcArgs make_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 f4, f32 f5, f32 f6, f32 f7)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    a.fr[3] = f7;
    for (i = 4; i < 8; i++) {
        a.fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    return a;
}

void fn_8c051556(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7, u32 param_8)
{
    /* r15 is 0x8cffe000 at entry; the frame is 0x70 bytes below it */
    u32 sp = 0x8cffe000u - 0x70u;
    TcArgs args;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    u32 r5;
    u32 g2;

    wr32(sp + 0x14u, param_1);
    wr32(sp + 0x1cu, param_2);
    wr32(sp + 0x0cu, param_3);
    wr32(sp + 0x38u, param_4);
    wr32(sp + 0x4cu, param_5);
    wr32(sp + 0x44u, param_6);
    wr32(sp + 0x40u, param_7);
    wr32(sp + 0x48u, param_8);
    fr4 = rdf32(sp + 0x14u);
    fr5 = rdf32(sp + 0x1cu);
    fr6 = rdf32(sp + 0x0cu);
    fr7 = rdf32(sp + 0x38u);

    args = make_args(sp, 0x8c0fc52cu, param_6, param_7, param_8, fr4, fr5, fr6, fr7);
    (void)tc_call(0x8c0553fcu, &args);

    r5 = rd32(sp + 0x4cu);
    g2 = rd32(0x8c0a77a0u);
    wr32(sp + 0x10u, g2);
    wr32(sp + 0x08u, rd32(sp + 0x1cu));
    wr32(sp + 0x3cu, rd32(sp + 0x14u));
    wr32(sp + 0x50u, 0u);
    wr32(sp + 0x54u, rd32(sp + 0x3cu));
    wr32(sp + 0x58u, rd32(sp + 0x08u));
    wr32(sp + 0x5cu, rd32(sp + 0x10u));
    args = make_args(sp, sp + 0x50u, r5, 0xe0000000u, param_8, fr4, fr5, fr6, fr7);
    (void)tc_call(0x8c058360u, &args);

    g2 = rd32(0x8c0a77a0u);
    r5 = rd32(sp + 0x44u);
    wr32(sp + 0x20u, g2);
    wr32(sp + 0x24u, rd32(sp + 0x1cu));
    wr32(sp + 0x28u, rd32(sp + 0x0cu));
    wr32(sp + 0x50u, 0u);
    wr32(sp + 0x54u, rd32(sp + 0x28u));
    wr32(sp + 0x58u, rd32(sp + 0x24u));
    wr32(sp + 0x5cu, rd32(sp + 0x20u));
    args = make_args(sp, sp + 0x50u, r5, 0xe0000000u, param_8, fr4, fr5, fr6, fr7);
    (void)tc_call(0x8c058360u, &args);

    g2 = rd32(0x8c0a77a0u);
    r5 = rd32(sp + 0x48u);
    wr32(sp + 0x34u, g2);
    wr32(sp + 0x30u, rd32(sp + 0x38u));
    wr32(sp + 0x2cu, rd32(sp + 0x14u));
    wr32(sp + 0x50u, 0u);
    wr32(sp + 0x54u, rd32(sp + 0x2cu));
    wr32(sp + 0x58u, rd32(sp + 0x30u));
    wr32(sp + 0x5cu, rd32(sp + 0x34u));
    args = make_args(sp, sp + 0x50u, r5, 0xe0000000u, param_8, fr4, fr5, fr6, fr7);
    (void)tc_call(0x8c058360u, &args);

    g2 = rd32(0x8c0a77a0u);
    r5 = rd32(sp + 0x40u);
    wr32(sp + 0x18u, g2);
    wr32(sp + 0x00u, rd32(sp + 0x38u));
    wr32(sp + 0x04u, rd32(sp + 0x0cu));
    wr32(sp + 0x50u, 0u);
    wr32(sp + 0x54u, rd32(sp + 0x04u));
    wr32(sp + 0x58u, rd32(sp + 0x00u));
    wr32(sp + 0x5cu, rd32(sp + 0x18u));
    args = make_args(sp, sp + 0x50u, r5, 0xf0000000u, param_8, fr4, fr5, fr6, fr7);
    (void)tc_call(0x8c058360u, &args);
}
