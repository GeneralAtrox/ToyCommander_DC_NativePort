#include "tc_rt.h"

s32 fn_8c09b1ee(s32 param_1)
{
    u32 slot = (u32)param_1 + 0x1044u;
    u32 p = rd32(slot);
    u32 b0 = rd8(p);
    u32 b1 = rd8(p + 1u);
    u32 b2 = rd8(p + 2u);
    u32 b3 = rd8(p + 3u);
    u32 r3;
    u32 r5;
    u32 next;

    r3 = (b1 << 16);
    r3 = r3 + (b2 << 8);
    r3 = r3 + (b0 << 24);
    r5 = r3 + b3;
    next = p + 4u;
    wr32(slot, next);
    return (s32)r5;
}
