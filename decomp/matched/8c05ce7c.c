#include "tc_rt.h"

u32 fn_8c05ce7c(s32 param_1, u32 param_2)
{
    TcArgs a0 = {0};
    TcArgs a1 = {0};
    TcArgs a2 = {0};
    u32 r13 = (u32)param_1;
    u32 r12 = param_2;
    u32 r0 = 0;
    u32 r4 = 0;
    u32 r11 = 0;
    u32 p = 0;
    u32 ret = 0;
    u32 sp = 0x8cffe000u;

    /* prologue: mov.l r13,r12,r11,r10,r9,r8 and sts.l PR pushed, then add #-0xc,r15 */
    sp -= 4;
    wr32(sp, sh4_r(13));
    sp -= 4;
    wr32(sp, sh4_r(12));
    sp -= 4;
    wr32(sp, sh4_r(11));
    sp -= 4;
    wr32(sp, sh4_r(10));
    sp -= 4;
    wr32(sp, sh4_r(9));
    sp -= 4;
    wr32(sp, sh4_r(8));
    sp -= 4;
    wr32(sp, 0); /* PR: not reachable through the runtime API */
    sp -= 0xc;

    if ((param_2 & 1) == 0) {
        a0.r[0] = r13;
        r0 = tc_call(0x8c053f5c, &a0);
    } else {
        r0 = 0x40;
        wr32(0x8c0fc39c, rd32(r13 + 0x40));
    }

    a1.r[0] = r13;
    a1.r[1] = param_2;
    a1.rlo[0] = r0;
    a1.rlo[1] = 0x1c02u;
    a1.rlo[2] = r13 + 0x30u;
    a1.rlo[3] = 0x8c081b40u;
    r0 = tc_call(0x8c081b40, &a1);
    r0 &= 2u;
    r12 |= r0;

    a2.r[0] = sp;
    a2.r[1] = rd32(r13 + 0x34u);
    (void)tc_call(0x8c060cb8, &a2);

    if (rd32(sp + 4u) == 0) {
        ret = 0;
    } else {
        r13 = 0x8c0fc398u;
        do {
            TcArgs a3 = {0};
            TcArgs a4 = {0};

            a3.r[0] = sp + 8u;
            a3.r[1] = rd32(sp);
            a3.r[2] = r12;
            (void)tc_call(0x8c05355a, &a3);

            r11 = rd32(rd32(r13));
            if ((r12 & 8u) != 0) {
                p = rd32(r13);
                wr32(p, rd32(p) & 0xfffffffbu);
            }

            a4.r[0] = sp;
            a4.r[1] = rd32(sp + 8u);
            r4 = tc_call(0x8c060cc4, &a4);
            wr32(rd32(r13), r11);
        } while (r4 != 0);
        ret = 1;
    }

    /* epilogue: add #0xc,r15 and the pops restore the saved registers; the return value is ret */
    return ret;
}
