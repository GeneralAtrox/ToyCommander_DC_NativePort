#include "tc_rt.h"

s32 fn_8c01c8ca(u32 param_1)
{
    /* r15 after sts.l PR,@-r15 and add #-8,r15: frame = 0x8cffdff4.
     * slot 0 = param_1, slot 4 = first call's result. */
    u32 frame = 0x8cffdff4;
    TcArgs a = {0};
    u32 r1;
    u32 r2;

    wr32(frame, param_1);
    a.r[0] = rd32(frame);
    r1 = tc_call(0x8c01ca2c, &a);
    wr32(frame + 4, r1);
    a.r[0] = rd32(frame);
    r2 = tc_call(0x8c01ca2c, &a);
    a.r[0] = rd32(frame + 4);
    a.r[1] = r2;
    /* tail call (jmp @r3): the callee's r0 is this function's result, but the function is void */
    return (s32)tc_call(0x8c02309a, &a);
}
