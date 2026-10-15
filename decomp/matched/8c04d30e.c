#include "tc_rt.h"

s32 fn_8c04d30e(u32 param_1, u32 param_2)
{
    TcArgs args = {0};
    u32 frame;
    u32 r4;

    /* r15 = 0x8cffe000 - 4 (mov.l r13,@-r15) - 4 (sts.l PR,@-r15) - 0x110 (add r0,r15) */
    frame = 0x8cffe000u - 0x8u - 0x110u;

    wr32(frame, param_1);

    args.r[0] = frame + 4u;
    args.r[1] = 268u;
    (void)tc_call(0x8c04eed8u, &args);

    args.r[0] = rd32(frame);
    args.r[1] = frame + 4u;
    r4 = tc_call(0x8c06ef0cu, &args);

    if (r4 != 0xffffffffu) {
        wr32(param_2, rd32(frame + 8u));
        wr32(param_2 + 16u, rd32(frame + 4u));

        args.r[0] = r4;
        args.r[1] = frame + 4u;
        args.rlo[0] = param_2 + 20u;
        args.rlo[1] = frame + 12u;
        (void)tc_call(0x8c067e88u, &args);
    }

    return (s32)r4;
}
