#include "tc_rt.h"

u32 fn_8c05cf50(s32 param_1)
{
    /* Stack frame base: entry SP (0x8cffe000) minus the six pushes (0x18) and the 0xc frame. */
    u32 frame = 0x8cffe000u - 0x24u;
    u32 r13;
    TcArgs args;

    wr32(frame, (u32)param_1);

    args.r[0] = frame + 4u;
    args.r[1] = rd32((u32)param_1 + 0x34u);
    args.r[2] = 0;
    args.r[3] = 0;
    tc_call(0x8c060cb8u, &args);

    if (rd32(frame + 8u) == 0) {
        return 0;
    }

    do {
        args.r[0] = 0;
        args.r[1] = 0;
        tc_call(0x8c0755aa, &args);

        args.r[0] = frame + 4u;
        args.r[1] = 0x8c072fa8u;
        tc_call(0x8c060cc4, &args);

        args.r[0] = 0;
        args.r[1] = 0;
        r13 = tc_call(0x8c07564c, &args);
    } while (r13 != 0);

    return 1;
}
