#include "tc_rt.h"

u32 fn_8c053f54(u32 param_1)
{
    u32 r0 = rd32(0x8c0fc3d4);
    wr32(0x8c0fc3d4, param_1);
    return r0;
}
