#include "tc_rt.h"

u32 fn_8c01c1c8(u32 param_1)
{
    TcArgs args0 = {{0}, {0}, {0}, {0}};
    TcArgs args1 = {{0}, {0}, {0}, {0}};
    TcArgs args2 = {{0}, {0}, {0}, {0}};
    u32 frame = 0x8cffe000u - 12u;
    u32 r13;
    u32 r0;

    /* mov.l r4,@r15 in the delay slot of the first bsr: param_1 lands in the frame slot. */
    wr32(frame, param_1);

    args0.r[0] = param_1;
    r13 = tc_call(0x8c01ca2c, &args0);
    if (r13 == 0) {
        return 0;
    }

    /* mov.l @r15,r4: reload the saved param_1 for the second call. */
    args1.r[0] = rd32(frame);
    r0 = tc_call(0x8c01ca2c, &args1);

    /* r4 = r13 (first result), r5 = r0 (second result). */
    args2.r[0] = r13;
    args2.r[1] = r0;
    r0 = tc_call(0x8c0268a8, &args2);
    return r0;
}
