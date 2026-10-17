#include "tc_rt.h"

u32 fn_8c098c40(s32 param_1, s32 param_2, s32 param_3)
{
    u32 p1 = (u32)param_1;
    u32 r5 = (u32)param_2;
    u32 r6 = (u32)param_3;
    u32 r7;
    u32 r14;
    u32 r1;
    u32 r2;
    u32 r3;

    /* mov.l r14,@-r15 : push of the caller's r14 (not available to this function) */
    wr32(0x8cffdffcu, 0u);

    r14 = rd32(p1 + 4u);
    r14 = rd32(r14 + 0x44u);
    if ((s32)r6 <= -1) {
        return 0xffffffffu;
    }
    r1 = rd32(r14 + 0x44u);
    if ((s32)r6 >= (s32)r1) {
        return 0xffffffffu;
    }
    if (r5 != 0u) {
        r5 = r6;
    } else {
        r2 = rd32(r14 + 0x44u);
        r7 = rd32(r14 + 0x38u);
        r5 = 0u;
        if ((s32)r2 > 0) {
            for (;;) {
                r3 = rd32(p1 + 4u);
                r2 = rd32(r3 + 4u);
                if ((u32)rd8(r7 + 8u) == r2) {
                    r6 = r6 - 1u;
                    if ((s32)r6 < 0) {
                        break;
                    }
                }
                r2 = rd32(r14 + 0x44u);
                r5 = r5 + 1u;
                r7 = r7 + 12u;
                if ((s32)r5 >= (s32)r2) {
                    break;
                }
            }
        }
    }

    r3 = rd32(r14 + 0x44u);
    if ((s32)r5 >= (s32)r3) {
        return 0xfffffffeu;
    }
    r2 = rd32(r14 + 0x38u);
    return (u32)rd8(r2 + r5 * 12u + 9u);
}
