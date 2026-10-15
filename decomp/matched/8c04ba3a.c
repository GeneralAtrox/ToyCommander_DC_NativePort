#include "tc_rt.h"

s32 fn_8c04ba3a(u32 param_1, u32 param_3, u32 param_4, u32 param_5, u32 param_6, s32 param_7)
{
    /* r15 after the prologue. The prologue's saves of r11-r13 and PR are not
       reproduced: their values come from the caller and are not inputs here. */
    u32 sp = 0x8cffe000u - 0x20u;
    TcArgs args = { 0 };
    u32 idx;
    u32 base;
    u32 i;
    u32 cnt;
    u32 p;
    u32 k;

    wr32(sp + 0x0u, param_4);
    wr32(sp + 0x4u, param_1);
    wr32(sp + 0x8u, param_5);
    wr32(sp + 0xcu, param_6);

    if (rd32(0x8c0a7558u) == 0u || param_3 == 0u) {
        return 0;
    }

    args.r[0] = param_3;
    args.r[1] = param_4;
    args.r[2] = param_5;
    args.r[3] = param_6;
    args.fr[0] = rdf32(sp + 0x4u);
    for (k = 0u; k < 8u; k++) {
        args.s[k] = rd32(sp + 4u * k);
    }
    idx = tc_call(0x8c04b266u, &args);
    if ((s32)idx < 0) {
        return 0;
    }

    base = 0x8c0da3b4u + idx * 156u;
    wr32(base + 0x74u, rd32(param_3));
    wr32(base + 0x78u, rd32(param_3 + 0x8u));
    wr16(base + 0xau, 0);

    cnt = rd32(base + 0x74u);
    if ((s32)cnt > 0) {
        i = 0u;
        do {
            p = rd32(base + 0x78u) + i * 140u;
            if (param_7 == 0) {
                if ((rd8(p) & 1u) != 0u || rd8(p + 0x2u) == 0u) {
                    wr16(base + 0xau, 1);
                }
            }
            wr32(base + 0x7cu + i * 4u, 0xffffffffu);
            i = i + 1u;
        } while ((s32)i < (s32)rd32(base + 0x74u));
    }

    wr32(base + 0x0u, 0u);
    wr16(base + 0x8u, 1);

    if (rd32(sp + 0x0u) == 0u) {
        wr32(base + 0x10u, 0u);
    } else {
        p = rd32(sp + 0x0u);
        wr32(base + 0x30u, rd32(p));
        wr32(base + 0x34u, rd32(p + 0x4u));
        wr32(base + 0x38u, rd32(p + 0x8u));
        wr32(base + 0x10u, 1u);
    }

    wr32(base + 0x24u, 0u);
    wr32(base + 0x2cu, 0u);
    wr32(base + 0x28u, 0u);
    wr32(base + 0xcu, rd32(sp + 0x4u));
    wr32(base + 0x70u, rd32(sp + 0x8u));
    wr32(base + 0x6cu, rd32(sp + 0xcu));

    p = rd32(0x8c0a7550u) + 1u;
    wr32(0x8c0a7550u, p);
    if (p == 0u) {
        wr32(0x8c0a7550u, 1u);
    }
    wr32(base + 0x4u, rd32(0x8c0a7550u));
    return (s32)rd32(0x8c0a7550u);
}
