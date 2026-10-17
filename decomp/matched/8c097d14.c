#include "tc_rt.h"

void fn_8c097d14(u32 param_1, s32 param_2)
{
    TcArgs a = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {0, 0, 0, 0}};
    u32 r14 = param_1;
    u32 r5 = (u32)param_2;
    u32 r7 = 0xf0u;
    u32 sp = 0x8cffdfecu; /* r15 (0x8cffe000) - 20: the local slot at @r15 */
    u32 r13;
    u32 r12;
    u32 r4;
    u32 r3;
    u32 r2;
    u32 r1;
    u32 ret2;
    u32 ret3;
    u32 ret4;

    /* clear the table words at +0x170, +0x16c, +0x78, then the block from +0x7c up to +0x16c */
    wr32(r14 + 0x170u, 0u);
    wr32(r14 + 0x16cu, 0u);
    r4 = r14 + 0x7cu;
    r3 = r14 + 0x7cu + r7;
    wr32(r14 + 0x78u, 0u);
    if (!(r4 >= r3)) {
        do {
            wr32(r4, 0u);
            r4 += 4u;
            wr32(r4, 0u);
            r4 += 4u;
            r3 = r14 + 0x7cu;
            wr32(r4, 0u);
            r3 += r7;
            r4 += 4u;
        } while (r4 < r3);
    }

    /* r13 = &table[param_2] (12-byte entries) */
    r13 = r5 << 1;
    r3 = r5;
    wr32(r14 + 0x48u, r5);
    r13 = r13 + r3;
    r2 = rd32(r14 + 0x38u);
    r13 = r13 << 2;
    r12 = rd32(r14);
    r13 = r13 + r2;
    wr32(sp, r12);
    r12 = rd32(r12 + 0xc4u);
    r3 = rd32(r13);
    r4 = rd32(sp);
    r12 = r12 + r3;
    r12 = r12 & 0xfffff800u;

    /* call 1: fn_8c09733a(*(param_1[0] + 0x6c), r12, 0, 0xf0) */
    a.r[0] = rd32(r4 + 0x6cu);
    a.r[1] = r12;
    a.r[2] = 0u;
    a.r[3] = r7;
    tc_call(0x8c09733au, &a);

    /* call 2: fn_8c081b74(param_1[5], r12) */
    r1 = r12;
    r2 = rd32(r14);
    r3 = rd32(r2 + 0xc4u);
    r3 = r3 + 4u;
    wr32(r14 + 0x20u, r3);
    wr32(r14 + 0x24u, r3);
    wr32(r14 + 0x68u, r12);
    a.rlo[0] = rd32(r14 + 0x14u);
    a.rlo[1] = r1;
    ret2 = tc_call(0x8c081b74u, &a);
    wr32(r14 + 0x60u, ret2);

    /* call 3: fn_8c081b74(param_1[5], *r13 + param_1[8]) */
    r1 = rd32(r13);
    r3 = rd32(r14 + 0x20u);
    r4 = rd32(r14 + 0x14u);
    r1 = r1 + r3;
    a.rlo[0] = r4;
    a.rlo[1] = r1;
    a.r[0] = r4;
    ret3 = tc_call(0x8c081b74u, &a);
    r2 = rd32(r13 + 4u);

    if (ret3 + r2 > r4) {
        /* call 4: fn_8c081b74(param_1[5], param_1[0x1a]) */
        r1 = rd32(r14 + 0x68u);
        a.rlo[0] = rd32(r14 + 0x14u);
        a.rlo[1] = r1;
        ret4 = tc_call(0x8c081b74u, &a);
        r3 = rd32(r14 + 0x60u);
        if (!(r3 >= ret4)) {
            wr32(r14 + 0x60u, rd32(r14 + 0x60u) + rd32(r14 + 0x14u));
        }
    }
}
