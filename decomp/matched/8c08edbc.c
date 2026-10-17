#include "tc_rt.h"

s32 fn_8c08edbc(s32 param_1, u32 param_2, u32 param_3, s32 param_4, s32 param_5)
{
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = (u32)param_1;
    u32 r5 = param_2;
    u32 r6 = param_3;
    u32 r7 = (u32)param_4;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r10 = (u32)param_5;
    u32 r11 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 r14 = 0u;
    u32 mac = 0u;
    u32 sp = 0x8cffdfdcu;
    TcArgs args = {0};

    r13 = rd32(r4 + 4u);
    wr32(sp, r13);
    r12 = rd32(sp);
    r12 = rd32(r12 + 0x44u);
    r13 = rd32(r13 + 4u);

    if (r7 == 2u) {
        r2 = rd32(r4 + 4u);
        r3 = rd32(r2 + 0x4cu);
        wr32(r4 + 0x10u, r3);
        r2 = rd32(r4 + 4u);
        r3 = rd32(r2 + 0x64u);
        wr32(r4 + 0x14u, r3);
        return (s32)rd32(r4 + 0x10u);
    }

    r14 = 0u;
    if (r7 == 0u) {
        if ((s32)r10 < 0) {
            return -1;
        }
        r2 = rd32(r4 + 0x14u);
        if ((s32)r2 >= (s32)r10) {
            if ((s32)r2 > (s32)r10) {
                r1 = rd32(r4 + 0x14u);
                r1 = r1 - r10;
                r10 = r1;
                r7 = 0xffffffffu;
            } else {
                r10 = r14;
            }
        } else {
            r1 = rd32(r4 + 0x14u);
            r10 = r10 - r1;
            r7 = 1u;
        }
    }

    if (r5 == 0u) {
        return -5;
    }
    if (r6 == 0u) {
        return -5;
    }
    r2 = rd32(r4 + 0x10u) + r7;
    if ((s32)r2 < 0) {
        return -5;
    }

    wr32(r5, r14);
    wr32(r6, r14);
    r11 = rd32(r4 + 0x10u);
    r2 = rd32(r12 + 0x38u);
    r11 = r11 + r7;
    r14 = r11 * 12u;
    r14 = r14 + r2;
    if (r7 == 1u || r7 == 0u) {
        r9 = rd32(r12 + 0x44u);
        r9 = r9 - r11;
    } else {
        r9 = r11 + 1u;
    }
    mac = r10 * r7;
    r3 = rd32(r4 + 0x14u);
    r8 = r7 * 12u;
    r2 = mac + r3;
    wr32(sp, r2);

    for (;;) {
        if ((s32)r9 <= 0) {
            r9 = r9 - 1u;
            break;
        }
        r9 = r9 - 1u;
        r0 = (u32)rd8(r14 + 8u);
        if (r0 == r13) {
            r10 = r10 - 1u;
            if ((s32)r10 <= 0) {
                break;
            }
        }
        r11 = r11 + r7;
        r14 = r14 + r8;
    }

    r7 = rd32(r12 + 0x10u);
    if (r7 == 5u || r7 == 7u) {
        r7 = rd32(r12 + 0x1a8u);
        if ((s32)r11 >= (s32)r7) {
            return -1;
        }
        r2 = rd32(r12 + 0x44u);
        if (r7 != r2) {
            goto L_eed0;
        }
        if ((u32)rd8(r14 + 8u) != r13) {
            return -1;
        }
    } else {
        r3 = rd32(r12 + 0x44u);
        if ((s32)r11 >= (s32)r3) {
            return -1;
        }
        if ((u32)rd8(r14 + 8u) != r13) {
            return -1;
        }
    }

L_eed0:
    if ((s32)r11 < 0) {
        return (s32)r11;
    }
    r1 = rd32(r14 + 4u);
    wr32(r6, r1);
    r0 = (u32)rd8(r14 + 9u);
    if ((r0 & 2u) != 0u) {
        return -4;
    }
    if ((r0 & 1u) == 0u) {
        return -2;
    }
    wr32(r4 + 0x10u, r11);
    r2 = rd32(sp);
    wr32(r4 + 0x14u, r2);
    r3 = rd32(r6);
    if (r3 == 0u) {
        return (s32)r11;
    }
    r1 = rd32(r14);
    r3 = rd32(r4 + 0x0cu);
    r2 = 0x8c081b74u;
    r1 = r1 + r3;
    r0 = rd32(r12 + 0x14u);
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    args.rlo[0] = r0;
    args.rlo[1] = r1;
    args.rlo[2] = r2;
    args.rlo[3] = r3;
    r0 = tc_call(0x8c081b74u, &args);
    r0 = r0 + rd32(r12 + 0x1cu);
    wr32(r5, r0);
    r0 = (u32)rd8(r14 + 9u);
    if ((r0 & 4u) != 0u) {
        r2 = rd32(r5);
        r3 = rd32(r12 + 0x14u);
        r2 = r2 + r3;
        wr32(r5, r2);
    }
    return (s32)r11;
}
