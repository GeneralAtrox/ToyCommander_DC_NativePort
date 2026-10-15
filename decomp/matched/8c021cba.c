#include "tc_rt.h"

u32 fn_8c021cba(s32 param_r4, s32 param_r5, s32 param_r6, u32 param_r7)
{
    /* r15 after the prologue: 0x8cffe000 - 7 saved registers (0x1c) - 0x38 locals */
    u32 sp = 0x8cffe000u - 0x54u;
    u32 p = param_r7;
    u32 t;
    u32 m3c;
    u32 m40;
    u32 idx;
    u32 bucket;
    u32 node;
    u32 x;
    u32 v;
    u32 flags;
    u32 best = 0;
    f32 res;

    wr32(sp + 0xc, (u32)param_r4);
    wr32(sp + 0x8, (u32)param_r5);
    wr32(sp + 0x4, (u32)param_r6);
    wr32(sp + 0x10, rd32(p));
    wrf32(sp, rdf32(p + 0x20));

    t = rd32(rd32(0x8c0c78a0u) + 0xcc);
    m40 = rd32(t + 0x40);
    m3c = rd32(t + 0x3c);
    idx = (u32)param_r4 + m3c * (u32)param_r6 * m40 + (u32)param_r5 * m3c;
    bucket = t + 0xacu + idx * 12u;

    node = rd32(bucket);
    while (node != 0) {
        if (rd32(node + 8) == 1) {
            x = rd32(node + 4);
            v = rd32(t);
            if (rd32(x + 0x6c) != v) {
                wr32(x + 0x6c, v);
                if (rd32(sp + 0x10) != x) {
                    flags = rd32(x + 0x64);
                    if ((flags & 2) == 0 && (flags & 4) != 0) {
                        TcArgs a = { { rd32(x + 0x108), sp + 0x2c, p + 4, p + 0x10 }, { 0 }, { 0 }, { 0 } };
                        res = tc_callf(0x8c05ff2c, &a);
                        if (rdf32(sp) > res) {
                            wrf32(sp, res);
                            wr32(sp + 0x20, rd32(sp + 0x2c));
                            wr32(sp + 0x24, rd32(sp + 0x30));
                            wr32(sp + 0x28, rd32(sp + 0x34));
                            best = x;
                        }
                    }
                }
            }
        }
        node = rd32(node);
    }

    if (best != 0) {
        if (rdf32(p + 0x20) > rdf32(sp)) {
            wr32(p + 0x24, rd32(sp + 0x20));
            wr32(p + 0x28, rd32(sp + 0x24));
            wr32(p + 0x2c, rd32(sp + 0x28));
            wrf32(p + 0x20, rdf32(sp));
            wr32(p + 0x30, best);
        }
    }

    if (rd32(p + 0x30) != 0) {
        TcArgs b = { { sp + 0x14, p + 0x24, 0, 0 }, { 0 }, { 0 }, { 0 } };
        (void)tc_call(0x8c04365e, &b);
        if (rd32(sp + 0x14) == rd32(sp + 0xc) &&
            rd32(sp + 0x18) == rd32(sp + 0x8) &&
            rd32(sp + 0x1c) == rd32(sp + 0x4)) {
            return 0;
        }
    }
    return 1;
}
