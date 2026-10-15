#include "tc_rt.h"

void fn_8c056db4(s32 param_1)
{
    TcArgs args = {0};
    u32 p;
    u32 r5;
    u32 x;
    u32 v;

    if (rd32(0x8c0a7874) != 2) {
        return;
    }

    p = rd32(0x8c0a77f0);
    args.r[1] = rd32(p + 0xc);
    args.r[0] = rd32(rd32(0x8c0a77f0) + 0x8);
    args.r[2] = (param_1 == 1) ? 1u : 0u;
    wr32(0x8c0a7878, tc_call(0x8c056a50, &args));

    x = rd32(rd32(0x8c0a77f0) + 0x4);
    if (x == 0xf) {
        r5 = 1;
    } else if (x == 0x18) {
        r5 = 4;
    } else if (x == 0x20) {
        r5 = 5;
    } else {
        r5 = 0;
    }

    v = rd32(rd32(0x8c0a77f0));
    args.r[0] = rd32(0x8c0a7878);
    args.r[1] = r5;
    args.r[2] = v & 0x200u;
    args.r[3] = v & 0x400u;
    (void)tc_call(0x8c06bf7c, &args);
    return;
}
