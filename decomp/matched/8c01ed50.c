#include "tc_rt.h"

void fn_8c01ed50(s32 param_1, u32 param_r5, u32 param_r6, u32 param_r7)
{
    /* Entry r15 is 0x8cffe000; push r13 and PR, then add #-4 leaves the
     * local slot at entry - 12. The r13/PR pushes save caller values that
     * are not inputs here, so only the local slot is modelled. */
    u32 frame = 0x8cffe000u - 12u;
    u32 r4 = (u32)param_1;
    u32 val;
    u32 p2;
    u32 r3;
    TcArgs args = {0};

    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }

    /* r13 = (r4 - 1) << 2; p2 = *(*(*0x8c0c78a0 + 0x1c8) + r13) */
    p2 = rd32(rd32(rd32(0x8c0c78a0u) + 0x1c8u) + ((r4 - 1u) << 2));

    val = rd32(p2 + 0x108u);
    wr32(frame, val);
    r3 = rd32(rd32(p2 + 0x100u));

    if ((s32)r3 >= 2) {
        args.r[0] = val;
        args.r[1] = param_r5;
        args.r[2] = param_r6;
        args.r[3] = param_r7;
        (void)tc_call(0x8c0624b6u, &args);

        wr32(p2 + 0x68u, rd32(p2 + 0x68u) | 0x10u);
        r3 = rd32(p2 + 0x64u);
        if ((r3 & 0x10u) == 0) {
            args.r[0] = p2 + 0xa4u;
            args.r[1] = param_r5;
            args.r[2] = param_r6;
            args.r[3] = param_r7;
            (void)tc_call(0x8c04472au, &args);
        }
    }
}
