#include "tc_rt.h"

u32 fn_8c04ea84(s32 param_1)
{
    u32 g = 0x8c0fc104u;
    u32 r0 = g;
    s32 r3 = 10;
    u32 r4 = (u32)param_1;
    u32 r5 = 1;
    u32 r1;
    u32 r2;
    u32 r6;
    u32 stk[16];
    u32 sp = 0;
    f32 fr0;
    f32 fr1;

    fr0 = (f32)r3;
    for (;;) {
        r2 = r4;
        if (r3 > (s32)r4) {
            break;
        }
        r5 = r5 + 1;
        fr1 = (f32)(s32)r4;
        fr1 = fr1 / fr0;
        r4 = (u32)sh4_ftrc(fr1);
        fr1 = (f32)(s32)r4;
        fr1 = fr1 * fr0;
        r6 = (u32)sh4_ftrc(fr1);
        r2 = r2 - r6;
        stk[sp] = r2;
        sp = sp + 1;
    }

    r1 = g;
    do {
        r4 = r4 + 0x30u;
        wr8(r1, (u8)r4);
        r5 = r5 - 1;
        r1 = r1 + 1;
        if (sp > 0) {
            sp = sp - 1;
            r4 = stk[sp];
        }
    } while (r5 != 0);

    wr8(r1, (u8)r5);
    return r0;
}
