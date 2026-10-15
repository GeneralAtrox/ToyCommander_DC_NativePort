#include "tc_rt.h"

u32 fn_8c01c146(u32 param_1)
{
    u32 slot = 0x8cffe000u - 4u;
    u32 r2 = rd32(param_1);
    u32 aligned = (r2 + 3u) & 0xfffffffcu;

    wr32(slot, aligned);
    wr32(param_1, aligned);
    r2 = rd32(aligned);
    wr32(slot, r2);
    wr32(param_1, rd32(param_1) + 4u);
    return r2;
}
