#include "tc_rt.h"

s32 fn_8c065e78(u32 param_1, u32 param_r4)
{
    TcArgs a;
    TcArgs none = { 0 };
    u32 sp;
    u32 r9;
    u32 r10;
    u32 r11;
    u32 r12;
    u32 r13;
    u32 end;
    u32 tag;
    u32 tmp;
    u32 r0v;

    /* prologue: 7 register pushes (28 bytes), then r15 -= 280 */
    sp = 0x8cffe000u - 28u - 280u;
    wr32(sp, param_1);

    /* 8c067e88(r4 = param_r4, r0 = sp+0x18, r1 = param_r4) */
    a = none;
    a.r[0] = param_r4;
    a.r[1] = param_1;
    a.rlo[0] = sp + 0x18u;
    a.rlo[1] = param_r4;
    (void)tc_call(0x8c067e88u, &a);

    /* 8c04c994(r4 = sp+0x18, r5 = ".FXB") */
    a = none;
    a.r[0] = sp + 0x18u;
    a.r[1] = 0x8c0a0a70u;
    (void)tc_call(0x8c04c994u, &a);

    /* 8c04ead0(r4 = sp+0x18) */
    a = none;
    a.r[0] = sp + 0x18u;
    r10 = tc_call(0x8c04ead0u, &a);
    if (r10 == 0) {
        return 0;
    }

    r13 = r10;
    r12 = 0;
    r9 = 0;
    end = r10 + rd32(0x8c0fc0bcu);
    wr32(sp + 0x4u, end);
    wr32(sp + 0x14u, 0);
    wr32(sp + 0xcu, 0);
    if (r13 >= end) {
        goto f88;
    }

loop:
    tag = rd32(r13);
    r13 += 4u;
    r11 = rd32(r13);
    r13 += 4u;

    if (tag == 0x54445846u) {
        goto fae;
    } else if (tag == 0x46445846u) {
        a = none;
        a.r[0] = r11;
        r12 = tc_call(0x8c04f0ccu, &a);
        if (r12 == 0) {
            goto fb8;
        }
        a = none;
        a.r[0] = r12;
        a.r[1] = r13;
        a.r[2] = r11;
        (void)tc_call(0x8c04efa8u, &a);
        tmp = rd32(sp);
        if (tmp != 0) {
            wr32(tmp, r11);
        }
    } else if (tag == 0x53584554u) {
        wr32(sp + 0x14u, rd32(r13));
        wr32(sp + 0x10u, r13 + 4u);
    } else if (tag == 0x53524556u) {
        if ((s32)rd32(r13) < 512) {
            goto fae;
        }
    } else if (tag == 0x53594442u) {
        wr32(sp + 0xcu, rd32(r13));
        wr32(sp + 0x8u, r13 + 4u);
    } else if (tag == 0x4c4f4f54u) {
        r9 = 1;
    }

    end = rd32(sp + 0x4u);
    r13 += r11;
    if (r13 >= end) {
        goto f88;
    }
    if (r9 == 0) {
        goto loop;
    }

f88:
    /* stack args of 8c065d24: [sp-4] = 0x8c065c8e, [sp-8] = sp+8 */
    wr32(sp - 4u, 0x8c065c8eu);
    wr32(sp - 8u, sp + 8u);
    a = none;
    a.r[0] = r12;
    a.r[1] = 0x8c0562c0u;
    a.r[2] = sp + 0x10u;
    a.r[3] = 0x8c05c5c8u;
    a.s[0] = sp + 8u;
    a.s[1] = 0x8c065c8eu;
    r0v = tc_call(0x8c065d24u, &a);
    if (r0v == 0) {
        goto fae;
    }
    a = none;
    a.r[0] = r10;
    (void)tc_call(0x8c04f102u, &a);
    return (s32)r12;

fae:
    if (r12 != 0) {
        a = none;
        a.r[0] = r12;
        (void)tc_call(0x8c04f102u, &a);
    }

fb8:
    a = none;
    a.r[0] = r10;
    (void)tc_call(0x8c04f102u, &a);
    return 0;
}
