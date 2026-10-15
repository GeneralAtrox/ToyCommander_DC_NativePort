#include "tc_rt.h"

u32 fn_8c06d500(s32 param_1)
{
    TcArgs args = {0};
    u32 r13 = (u32)param_1;
    u32 r0v;
    u32 r1v;
    u32 r2v;
    u32 r3v;

    if ((rd8(r13 + 0xbb) & 8) != 0) {
        return 0x7fffffffu;
    }

    args.r[0] = r13;
    (void)tc_call(0x8c06d424u, &args);

    r3v = rd32(r13 + 0xa0);
    r2v = rd32(r13 + 0x244);
    r1v = r2v * r3v;
    r0v = rd32(r13 + 0x58);

    args.r[0] = 0;
    args.rlo[0] = r0v;
    args.rlo[1] = r1v;
    args.rlo[2] = r2v;
    args.rlo[3] = r3v;
    return tc_call(0x8c067c64u, &args);
}
