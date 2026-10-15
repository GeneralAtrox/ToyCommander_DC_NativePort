#include "tc_rt.h"

u32 fn_8c06dc28(s32 param_1)
{
    u32 base;
    u32 sp;
    u32 old;
    u32 ret;
    u32 r12;
    u32 p;
    u32 v;
    u32 v2;
    u32 a1;
    u32 a2;
    TcArgs a = {{0u, 0u, 0u, 0u}, {0}, {0}, {0}};

    base = (u32)param_1;
    sp = 0x8cffe000u;

    /* prologue: push r13, r12, r11, r10, r9, r8, PR (caller register values are not tracked: 0) */
    wr32(sp - 4u, 0u);
    wr32(sp - 8u, 0u);
    wr32(sp - 12u, 0u);
    wr32(sp - 16u, 0u);
    wr32(sp - 20u, 0u);
    wr32(sp - 24u, 0u);
    wr32(sp - 28u, 0u);
    sp = sp - 28u;

    /* global counter at 0x8c0a8954: increment; first time only, call fn_8c08e068(1, 1) */
    old = rd32(0x8c0a8954u);
    wr32(0x8c0a8954u, old + 1u);
    if (old == 0u) {
        a.r[0] = 1u;
        a.r[1] = 1u;
        (void)tc_call(0x8c08e068u, &a);
    }

    /* fn_8c08e22c(0, 0, 0x9000, 8, s0 = 2, s1 = 0) */
    wr32(sp - 4u, 0u);
    wr32(sp - 8u, 2u);
    a.r[0] = 0u;
    a.r[1] = 0u;
    a.r[2] = 0x9000u;
    a.r[3] = 8u;
    a.s[0] = 2u;
    a.s[1] = 0u;
    ret = tc_call(0x8c08e22cu, &a);
    wr32(base + 0x18u, ret);

    if (ret != 0u) {
        r12 = 0u;
        do {
            /* first half: store fn_8c04c164(0x12020) at base+0x228+r12, masked copy to base+0x220+r12 */
            a1 = base + 0x228u + r12;
            wr32(sp - 4u, a1);
            a.r[0] = 0x12020u;
            a.r[1] = 0u;
            a.s[0] = a1;
            v = tc_call(0x8c04c164u, &a);
            p = rd32(sp - 4u);
            wr32(p, v);
            v2 = rd32(base + 0x228u + r12);
            wr32(base + 0x220u + r12, (v2 + 0x1fu) & 0xffffffe0u);
            r12 = r12 + 4u;

            /* second half */
            a2 = base + 0x228u + r12;
            wr32(sp - 4u, a2);
            a.r[0] = 0x12020u;
            a.r[1] = 0u;
            a.s[0] = a2;
            v = tc_call(0x8c04c164u, &a);
            p = rd32(sp - 4u);
            wr32(p, v);
            v2 = rd32(base + 0x228u + r12);
            wr32(base + 0x220u + r12, (v2 + 0x1fu) & 0xffffffe0u);
            r12 = r12 + 4u;
        } while (r12 < 8u);
    }

    /* function pointer table */
    wr32(base + 0x34u, 0x8c06dc28u);
    wr32(base + 0x38u, 0x8c06dba0u);
    wr32(base + 0x3cu, 0x8c06d604u);
    wr32(base + 0x40u, 0x8c06d942u);
    wr32(base + 0x44u, 0x8c06da5au);
    wr32(base + 0x48u, 0x8c06d9d0u);
    wr32(base + 0x4cu, 0x8c06da24u);
    wr32(base + 0x50u, 0x8c06d500u);

    return 0u;
}
