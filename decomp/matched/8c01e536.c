#include "tc_rt.h"

u32 fn_8c01e536(u32 param_1)
{
    /* r15 at entry is 0x8cffe000. The prologue pushes r13 and PR (8 bytes)
     * and subtracts 16 for locals, so the frame base is 0x8cffe000 - 24. */
    u32 frame = 0x8cffe000u - 24u;
    TcArgs a = {0};
    TcArgs b = {0};
    u32 r5;
    u32 i;

    /* Four calls to 0x8c01ca2c with r4 = param_1; results stored at frame+0..+12. */
    a.r[0] = param_1;
    wr32(frame + 0u, tc_call(0x8c01ca2c, &a));
    wr32(frame + 4u, tc_call(0x8c01ca2c, &a));
    wr32(frame + 8u, tc_call(0x8c01ca2c, &a));
    wr32(frame + 12u, tc_call(0x8c01ca2c, &a));

    /* Fifth call: result is pushed at frame-4 (mov.l r0,@-r15). */
    r5 = tc_call(0x8c01ca2c, &a);
    wr32(frame - 4u, r5);

    /* Call 0x8c0211cc with r4..r7 = the first four results and the pushed
     * fifth result as its stack word @(0,r15). */
    b.r[0] = rd32(frame + 0u);
    b.r[1] = rd32(frame + 4u);
    b.r[2] = rd32(frame + 8u);
    b.r[3] = rd32(frame + 12u);
    for (i = 0u; i < 8u; i++) {
        b.s[i] = rd32(frame - 4u + 4u * i);
    }
    (void)tc_call(0x8c0211cc, &b);

    return 0;
}
