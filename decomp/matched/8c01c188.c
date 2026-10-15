#include "tc_rt.h"

u32 fn_8c01c188(u32 param_1)
{
    TcArgs args = { { 0 }, { 0 }, { 0 }, { 0 } };
    u32 first;
    u32 second;
    u32 ptr;

    /* sts.l PR,@-r15 stores the caller's PR at 0x8cffdffc. PR is not visible through
       the runtime API, so that store is not reproduced. */
    /* add #-0x8,r15 -> frame at 0x8cffdff4; mov.l r4,@r15 */
    wr32(0x8cffdff4u, param_1);

    /* bsr 0x8c01ca2c, r4 = param_1 */
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);

    /* mov.l r0,@(0x4,r15) */
    wr32(0x8cffdff8u, first);

    /* bsr 0x8c01ca2c, delay slot mov.l @r15,r4 */
    args.r[0] = rd32(0x8cffdff4u);
    second = tc_call(0x8c01ca2c, &args);

    /* mov r0,r5; jsr @r3 (0x8c0268ca), delay slot mov.l @(0x4,r15),r4 */
    args.r[0] = rd32(0x8cffdff8u);
    args.r[1] = second;
    ptr = tc_call(0x8c0268ca, &args);

    /* mov.l @r0,r0 */
    return rd32(ptr);
}
