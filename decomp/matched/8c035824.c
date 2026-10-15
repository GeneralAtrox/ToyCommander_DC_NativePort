#include "tc_rt.h"

void fn_8c035824(s32 param_1)
{
    u32 base = rd32((u32)param_1 + 0x10cu);

    wr32(base + 0xb0u, 0u);
    wr32(base + 0xb4u, 0u);
    wr32(base + 0xb8u, 0u);
    wr32(base + 0xbcu, 0u);
}
