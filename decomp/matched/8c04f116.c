#include "tc_rt.h"

u32 fn_8c04f116(s32 param_1)
{
    TcArgs args = { { 0, 0, 0, 0 }, { 0 } };
    u32 r4;
    u32 r5;

    args.r[0] = (u32)param_1 + 0x20u;
    r4 = tc_call(0x8c0b3edeu, &args);
    if (r4 == 0) {
        return 0;
    }
    r5 = (r4 + 0x20u) & 0xffffffe0u;
    wr8(r5 - 1u, (u8)(r5 - r4));
    return r5;
}
