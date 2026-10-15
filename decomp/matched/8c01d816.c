#include "tc_rt.h"

u32 fn_8c01d816(u32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
    u32 first;
    u32 second;

    /* sts.l PR,@-r15 at 0x8cffdffc: the return address is not visible to C, so it is not stored. */
    /* add #-0x8,r15: r15 = 0x8cffdff4 */
    wr32(0x8cffdff4, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    wr32(0x8cffdff8, first);

    args.r[0] = rd32(0x8cffdff4);
    second = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(0x8cffdff8);
    args.r[1] = second;
    (void)tc_call(0x8c01f640, &args);

    /* add #0x8,r15; lds.l @r15+,PR; rts; mov #0,r0 */
    return 0;
}
