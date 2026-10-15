#include "tc_rt.h"

u32 fn_8c04f0cc(s32 param_1)
{
    TcArgs args = {0};
    u32 x;
    u32 y;

    args.r[0] = (u32)param_1 + 4u;
    x = tc_call(0x8c0b3edeu, &args);
    if (x == 0) {
        return 0;
    }
    y = (x + 4u) & 0xfffffffcu;
    wr8(y - 1u, (u8)(y - x));
    return y;
}
