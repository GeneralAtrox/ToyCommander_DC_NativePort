#include "tc_rt.h"

u32 fn_8c04ff54(u32 param_1, u32 param_2, u32 param_3, u32 param_r4, u32 param_r5)
{
    TcArgs args = { { param_r4, param_r5, param_1, param_2 }, { 0 } };
    u32 p;

    p = tc_call(0x8c04ff32u, &args);
    wr32(param_1, rd32(p) - 0xcu);
    wr32(param_2, rd32(p + 0x4u));
    wr32(param_3, rd32(p + 0x8u));
    return p + 0xcu;
}
