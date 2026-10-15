#include "tc_rt.h"

void fn_8c0474dc(s32 param_1)
{
    u32 base = (u32)param_1;
    /* r15 after the prologue: locals at +0 (product), +4 (outer index), +8 (row base) */
    u32 sp = 0x8cffdfe0u;
    u32 r6 = rd32(rd32(0x8c0c78a0u) + 0xccu);
    u32 r8 = r6 + 0xacu;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 r5;
    u32 node;
    u32 obj;

    wr32(sp, rd32(r6 + 0x40u) * rd32(r6 + 0x3cu));
    r10 = rd32(base + 0x10u) * rd32(sp);
    wr32(sp + 8u, rd32(base + 0xcu) * rd32(r6 + 0x3cu));
    wr32(sp + 4u, rd32(base + 0x10u));

    while ((s32)rd32(sp + 4u) < (s32)rd32(base + 0x1cu)) {
        r12 = rd32(sp + 8u);
        r11 = rd32(base + 0xcu);
        while ((s32)r11 < (s32)rd32(base + 0x18u)) {
            r13 = rd32(base + 0x8u);
            while ((s32)r13 < (s32)rd32(base + 0x14u)) {
                r5 = ((r13 + r10 + r12) * 12u) + r8;
                node = rd32(r5);
                while (node != 0u) {
                    if (rd32(node + 0x8u) == 1u) {
                        obj = rd32(node + 0x4u);
                        if (rd32(obj + 0x6cu) != rd32(r6)) {
                            wr32(obj + 0x6cu, rd32(r6));
                            wr32(obj + 0x68u, rd32(obj + 0x68u) | 0x10u);
                            if ((rd32(obj + 0x64u) & 0x00800000u) != 0u) {
                                wr32(obj + 0x64u, rd32(obj + 0x64u) & 0xfeffffffu);
                            }
                        }
                    }
                    node = rd32(node);
                }
                r13 = r13 + 1u;
            }
            r12 = r12 + rd32(r6 + 0x3cu);
            r11 = r11 + 1u;
        }
        wr32(sp + 4u, rd32(sp + 4u) + 1u);
        r10 = r10 + rd32(sp);
    }
}
