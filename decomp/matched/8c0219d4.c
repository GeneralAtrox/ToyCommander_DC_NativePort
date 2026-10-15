#include "tc_rt.h"

void fn_8c0219d4(s32 param_1)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f}};
    u32 p;
    u32 x;
    u32 base;
    u32 m;
    u32 q;
    s32 fpul;
    f32 fr2;
    f32 fr3;

    if (rd32(0x8c0a5ac4u) == 0u) {
        return;
    }
    if (param_1 == 0) {
        return;
    }
    p = (u32)param_1;
    if (p == 0xffffffffu) {
        p = rd32(0x8c0a72bcu);
    }
    x = rd32(rd32(0x8c0c78a0u) + 0x1c8u);
    x = rd32(x + ((p - 1u) << 2));
    if ((s32)rd32(rd32(x + 0x100u)) < 9) {
        return;
    }

    base = rd32(x + 0x10cu);
    m = rd32(base + 0x13cu);
    fpul = (s32)rd32(base + 0xfcu);
    q = 0x8c0d5904u + 620u * m;

    fr3 = (f32)fpul;
    fr2 = rdf32(q + 0x258u);
    fr2 = fr2 * fr3;
    fpul = sh4_ftrc(fr2);
    wr32(base + 0x100u, (u32)fpul);

    fpul = (s32)rd32(base + 0x220u);
    fr2 = rdf32(q + 0x25cu);
    fr3 = (f32)fpul;
    fr2 = fr2 * fr3;
    fpul = sh4_ftrc(fr2);
    wr32(base + 0x224u, (u32)fpul);

    wr32(base + 0x274u, rd32(q + 0x260u));
    wr32(base + 0x290u, rd32(q + 0x264u));
    wr32(base + 0x2acu, rd32(q + 0x268u));

    if ((s32)rd32(base + 0x100u) <= 0) {
        wr32(base + 0x100u, 1u);
    }

    args.r[0] = base + 0x228u;
    args.r[1] = 0u;
    args.r[2] = rd32(base + 0x224u);
    args.r[3] = args.r[2];
    (void)tc_call(0x8c014bd8u, &args);
}
