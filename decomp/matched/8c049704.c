#include "tc_rt.h"

void fn_8c049704(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    u32 x;
    u32 y;
    u32 r11;
    u32 r12;
    u32 r13;

    if (rd32(0x8c0a72fcu) != 0) {
        return;
    }
    if ((rd32((u32)param_1 + 0x64u) & 1u) == 0) {
        return;
    }
    x = rd32((u32)param_1 + 0x10cu);
    y = rd32(x + 0x140u);
    if (rd32(x + 0x158u) != 0) {
        return;
    }

    /* The original also pushes the constant 8 as a fifth, stack-passed argument. */
    if (param_2 >= 500) {
        r11 = 3u;
        r12 = 0x1eu;
        r13 = 500u;
    } else {
        r11 = 1u;
        r12 = 0x14u;
        r13 = 150u;
    }

    args.r[0] = rd32(y + 0x214u);
    args.r[1] = r11;
    args.r[2] = r12;
    args.r[3] = r13;
    args.s[0] = 8u;
    tc_call(0x8c066cb8u, &args);
}
