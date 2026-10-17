#include "tc_rt.h"

s32 fn_8c09b2ce(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 p;
    u32 c;
    u32 b1;
    u32 b2;
    u32 b3;
    u32 b4;
    u32 b5;
    u32 b6;
    u32 b7;
    u32 b8;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 idx;
    u32 r3;
    u32 r5;
    u32 frame = 0x8cffdff8u;

    p = rd32(base + 0x1044u);
    b1 = rd8(p);

    c = rd32(base + 0x10fcu);
    wr32(base + 0x10fcu, c + 1u);
    idx = c & 3u;
    b5 = rd8(base + 0x10f8u + idx);
    v1 = (u32)(b1 ^ b5) & 0xffu;
    wr32(frame, v1);
    r3 = v1 << 8;

    b6 = rd8(p + 1u);

    c = rd32(base + 0x10fcu);
    wr32(base + 0x10fcu, c + 1u);
    idx = (c & 3u);
    b2 = rd8(base + 0x10f8u + idx);
    r3 = r3 + ((b6 ^ b2) & 0xffu);
    wr32(frame, r3);
    v2 = r3;

    r5 = v2 << 8;
    b7 = rd8(p + 2u);

    c = rd32(base + 0x10fcu);
    wr32(base + 0x10fcu, c + 1u);
    idx = c & 3u;
    b3 = rd8(base + 0x10f8u + idx);
    v3 = (v2 << 8) + ((b7 ^ b3) & 0xffu);
    wr32(frame, v3);
    r5 = v3 << 8;

    b8 = rd8(p + 3u);

    c = rd32(base + 0x10fcu);
    wr32(base + 0x10fcu, c + 1u);
    idx = c & 3u;
    b4 = rd8(base + 0x10f8u + idx);
    p = rd32(base + 0x1044u);
    wr32(base + 0x1044u, p + 4u);

    r5 = r5 + ((b8 ^ b4) & 0xffu);
    return (s32)r5;
}
