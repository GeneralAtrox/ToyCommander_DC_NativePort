#include "tc_rt.h"

s32 fn_8c01c6c8(void)
{
    TcArgs args = {{0}, {0}, {0}, {0}};

    /* mov.l 0x8c01c830,r3 / mov.l @r3,r4: load the global before the jump */
    args.r[0] = rd32(0x8c0a72bc);

    /* jmp @r2 with r2 = 0x8c02018a: tail call, the callee's r0 is our r0 */
    return (s32)tc_call(0x8c02018a, &args);
}
