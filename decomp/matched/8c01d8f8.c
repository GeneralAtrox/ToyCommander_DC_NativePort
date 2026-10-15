#include "tc_rt.h"

u32 fn_8c01d8f8(u32 param_1)
{
    TcArgs args = {0};
    /* r15 after sts.l PR,@-r15 (4 bytes) and add #-8,r15 */
    u32 frame = 0x8cffe000u - 12u;
    u32 first;
    u32 second;

    wr32(frame, param_1);
    args.r[0] = param_1;
    first = tc_call(0x8c01ca2c, &args);
    wr32(frame + 4u, first);

    args.r[0] = rd32(frame);
    second = tc_call(0x8c01ca2c, &args);

    args.r[0] = rd32(frame + 4u);
    args.r[1] = second;
    (void)tc_call(0x8c021afc, &args);
    return 0;
}
