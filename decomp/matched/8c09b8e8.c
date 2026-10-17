#include "tc_rt.h"

u32 fn_8c09b8e8(s32 param_1)
{
    TcArgs a = {0};
    u32 sp;
    u32 r14, r13, r12, r11, r9, r8, r1, r2, r3;
    u32 ret;

    sp = 0x8cffe000u;

    /* prologue: push r14, r13, r12, r11, r10, r9, r8, PR.
     * The incoming values of these registers are not inputs; they are written as 0. */
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);
    sp -= 4u; wr32(sp, 0u);

    r14 = (u32)param_1;

    a.r[0] = (u32)param_1;
    a.r[1] = 0xa0000112u;
    ret = tc_call(0x8c09b3b0u, &a);

    while ((s32)ret > 0) {
        r2 = 3u;
        r13 = rd32(r14 + 0x1044u);
        wr32(r14 + 0x1044u, r13 + 1u);
        r1 = r14 + 0x10f8u;
        r3 = rd32(r14 + 0x10fcu);
        wr32(r14 + 0x10fcu, r3 + 1u);
        r3 = r3 & r2;
        r13 = (u32)(s32)(s8)rd8(r13);
        r1 = r1 + r3;
        r3 = (u32)(s32)(s8)rd8(r1);
        r13 = r13 ^ r3;
        r3 = rd32(r14 + 0x1044u);
        r13 = r13 & 0xffu;
        wr32(r14 + 0x1044u, r3 + 1u);
        r1 = rd32(r14 + 0x10fcu);
        wr32(r14 + 0x10fcu, r1 + 1u);

        a.r[0] = r14;
        ret = tc_call(0x8c09b366u, &a);
        r8 = (u32)(s32)(s16)ret;
        r12 = 0x2c4u + r14;
        if (r13 == 8u) {
            r12 = r12 + 0x80u;
        }
        r13 = r13 - 1u;
        r9 = 0u;
        if ((s32)r8 > 0) {
            do {
                r11 = 0u;
                if ((s32)r13 > 0) {
                    do {
                        sp -= 4u;
                        wr32(sp, r12);
                        r12 = r12 + 2u;
                        a.r[0] = r14;
                        ret = tc_call(0x8c09b366u, &a);
                        r1 = rd32(sp);
                        sp += 4u;
                        r11 = r11 + 1u;
                        wr16(r1, (u16)(((u32)(s32)(s16)ret) << 8));
                        r9 = r9 + 1u;
                    } while ((s32)r11 < (s32)r13);
                }
                r12 = r12 + 2u;
            } while ((s32)r9 < (s32)r8);
        }

        a.r[0] = r14;
        a.r[1] = 0xa0000112u;
        ret = tc_call(0x8c09b3b0u, &a);
    }

    /* epilogue: pop r8..r14 and PR (the saved values are not outputs) */
    sp += 32u;
    return 0u;
}
