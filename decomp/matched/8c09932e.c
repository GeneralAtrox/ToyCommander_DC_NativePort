#include "tc_rt.h"

/* Builds the argument block for a call: r4..r6 as given, and the words at
 * @(0,r15)..@(28,r15) of the caller's frame as the callee's stack words. */
static TcArgs tc_make(u32 r4v, u32 r5v, u32 r6v, u32 sp)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 i;

    a.r[0] = r4v;
    a.r[1] = r5v;
    a.r[2] = r6v;
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4u * i);
    }
    return a;
}

s32 fn_8c09932e(u32 param_1, u32 param_2)
{
    const u32 sp = 0x8cffdff0u; /* r15 after the prologue (0x8cffe000 - 16) */
    TcArgs a;
    u32 g;
    u32 r14 = 0;
    u32 ret;
    s32 cnt = 0;
    s32 r5 = 0;

    wr32(sp, param_1);
    wr32(sp + 4u, param_2);

    g = rd32(0x8c0b023cu);
    if (g != 0u && rd32(g + 8u) != 0u) {
        r14 = rd32(g + 8u);
        cnt = (s32)rd32(g + 0x14u);
        if (cnt > 0) {
            do {
                if (rd32(r14 + 0xcu) == 0u) {
                    break;
                }
                r5 = r5 + 1;
                r14 = r14 + 0x1b0u;
            } while (r5 < cnt);
        }
        if (r5 >= cnt) {
            return 0;
        }
    } else {
        a = tc_make(1u, 0x1b0u, 0u, sp);
        r14 = tc_call(0x8c04c18cu, &a);
        if (r14 == 0u) {
            return 0;
        }
    }

    a = tc_make(param_1, 2u, 0u, sp);
    ret = tc_call(0x8c04c164u, &a);
    wr32(r14 + 8u, ret);
    if (ret != 0u) {
        wr32(r14 + 0x38u, ret);
        wr32(r14 + 0x3cu, param_2);
        wr32(r14 + 0x20u, 0x810u);
        wr32(r14 + 0x24u, 0x810u);
        wr32(r14 + 0xcu, param_1);
        return (s32)r14;
    }

    g = rd32(0x8c0b023cu);
    if (g == 0u || rd32(g + 8u) == 0u) {
        a = tc_make(r14, 0u, 0u, sp);
        (void)tc_call(0x8c04c1beu, &a);
    }
    return 0;
}
