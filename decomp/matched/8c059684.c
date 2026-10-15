#include "tc_rt.h"

void fn_8c059684(s32 param_1, s32 param_2)
{
    u32 r4;
    u32 r5;
    u32 r12;
    u32 r13;
    u32 uVar2;
    u32 p;
    u32 b;
    u32 c;
    u32 d;

    /* 8c059684..8c05968c: saves of r13, r12, PR and the frame; r13 and PR are not modelled.
     * 8c05968c: mov.l r5,@r15 (param_2). 8c05968e: mov r4,r12 */
    r12 = (u32)param_1;
    wr32(0x8cffdff8u, r12);
    wr32(0x8cffdfecu, (u32)param_2);

    /* 8c059690..8c0596a0 and 8c0596ec: uVar2 = param_1 ? [param_1+0x18] : ([0x8c1128c4] ? [..+0x18] : 0) */
    r5 = r12;
    if (r5 == 0) {
        r5 = rd32(0x8c1128c4u);
    }
    if (r5 == 0) {
        uVar2 = 0;
    } else {
        uVar2 = rd32(r5 + 0x18u);
    }
    /* 8c0596f2: mov.l r4,@(0x4,r15) */
    wr32(0x8cffdff0u, uVar2);

    /* 8c0596ee..8c0596f8: r0 = fn_8c077ab2(param_1, 0x7000000a) */
    r4 = r12;
    {
        TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
        a.r[0] = r4;
        a.r[1] = 0x7000000au;
        r13 = tc_call(0x8c077ab2u, &a);
    }
    if (r13 == 0) {
        return;
    }

    /* 8c0596fe..8c059722: if (param_2 == -1 && [0x8c0a7c08] != 0) { ... } */
    if ((u32)param_2 == 0xffffffffu && rd32(0x8c0a7c08u) != 0) {
        p = rd32(r13 + 0x550u);
        wr32(p + 0x60u, rd32(p + 0x60u) & 0xfffffffdu);
        r4 = 0x8c0fcf10u;
        {
            TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
            a.r[0] = r4;
            tc_call(0x8c054cfc, &a);
        }
        wr32(0x8c0a7c08u, 0u);
    }

    /* 8c059728..8c059736: param_2 == 0x7000000a && (uVar2 & 0x200) */
    if ((u32)param_2 == 0x7000000au && (uVar2 & 0x200u) != 0) {
        /* 8c059738..8c05973e: if ([[r13+0x568]+0x10] != -1) */
        p = rd32(r13 + 0x568u);
        if (rd32(p + 0x10u) != 0xffffffffu) {
            /* 8c059742..8c059756: fn_8c067e88(r4, r0 = r13+0x200, r1 = [[r13+0x5a4] + ([[r13+0x568]+0x10] << 2)]) */
            b = rd32(r13 + 0x5a4u);
            c = rd32(p + 0x10u);
            d = rd32(b + (c << 2));
            {
                TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
                a.r[0] = r4;
                a.rlo[0] = r13 + 0x200u;
                a.rlo[1] = d;
                tc_call(0x8c067e88u, &a);
            }
            /* 8c059758..8c05975a: bsr fn_8c0592c0 with r4 = r13 */
            r4 = r13;
            {
                TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
                a.r[0] = r4;
                tc_call(0x8c0592c0u, &a);
            }
        }

        /* 8c05975c..8c059768: if (r12 == [0x8c1128c8]) fn_8c077da8() */
        if (r12 == rd32(0x8c1128c8u)) {
            TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
            tc_call(0x8c077da8u, &a);
        }

        /* 8c05976a..8c059776: [r12+0x5c] |= 0x400; [0x8c1128cc] = 1 */
        wr32(r12 + 0x5cu, rd32(r12 + 0x5cu) | 0x400u);
        wr32(0x8c1128ccu, 1u);

        /* 8c05977a..8c059788: tail call fn_8c07c8d8(r4 = [r13+0x550]) */
        r4 = rd32(r13 + 0x550u);
        {
            TcArgs a = { { 0 }, { 0 }, { 0 }, { 0 } };
            a.r[0] = r4;
            tc_call(0x8c07c8d8u, &a);
        }
    }
}
