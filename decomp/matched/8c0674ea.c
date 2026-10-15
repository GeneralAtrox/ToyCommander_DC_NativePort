#include "tc_rt.h"

void fn_8c0674ea(s32 param_1, u32 param_2)
{
    u32 base;
    u32 dst;
    u32 src;
    u32 cnt;
    u8 b;

    base = 0x8c0fd894u + (u32)param_1 * 0x614u;
    dst = base + 0x14u;
    src = param_2;
    cnt = 0x600u;
    do {
        cnt = cnt - 3u;

        b = rd8(src);
        src = src + 1u;
        wr8(dst, (u8)((b == 0) ? 8u : 0u));
        dst = dst + 1u;

        b = rd8(src);
        src = src + 1u;
        wr8(dst, (u8)((b == 0) ? 8u : 0u));
        dst = dst + 1u;

        b = rd8(src);
        src = src + 1u;
        wr8(dst, (u8)((b == 0) ? 8u : 0u));
        dst = dst + 1u;
    } while (cnt != 0u);

    wr32(base, rd32(base) | 9u);
}
