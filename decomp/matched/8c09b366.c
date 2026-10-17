#include "tc_rt.h"

s32 fn_8c09b366(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 a;
    u32 b;
    u32 a0;
    u32 a1;
    u32 c;
    u32 b1;
    u32 b2;
    u32 v0;
    u32 r;
    u32 cur;

    a = rd32(p + 0x1044u);          /* pointer A */
    b = p + 0x10f8u;                /* table B (4 bytes) */
    a0 = (u32)rd8(a);
    c = rd32(p + 0x10fcu);          /* counter */
    wr32(p + 0x10fcu, c + 1u);
    b1 = (u32)rd8(b + (c & 3u));
    c = rd32(p + 0x10fcu);
    wr32(p + 0x10fcu, c + 1u);
    b2 = (u32)rd8(b + (c & 3u));
    a1 = (u32)rd8(a + 1u);
    v0 = (a0 ^ b1) & 0xffu;
    r = (v0 << 8) + ((a1 ^ b2) & 0xffu);
    cur = rd32(p + 0x1044u);
    wr32(p + 0x1044u, cur + 2u);
    return (s32)r;
}
