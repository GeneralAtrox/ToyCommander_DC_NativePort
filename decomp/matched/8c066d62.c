#include "tc_rt.h"

u32 fn_8c066d62(s32 param_1, s32 param_2, s32 param_3)
{
    TcArgs args = {0};
    u32 e;
    u32 src;
    u32 i;
    u32 f1;
    u32 a;
    u32 b;

    e = 0x8c0a88bcu + (u32)param_1 * 24u;
    if ((s32)rd32(e + 4u) > param_3) {
        return 1;
    }

    src = 0x8c0a0e5cu + (u32)param_2 * 12u;
    for (i = 0u; i < 8u; i++) {
        wr8(e + 0x10u + i, rd8(src + i));
    }
    wr32(e + 8u, rd32(src + 8u));
    a = rd32(0x8c0a76c4u);
    b = rd32(0x8c0a891cu);
    wr32(e + 12u, a + b);
    wr32(e + 4u, (u32)param_3);
    if (rd32(0x8c0a891cu) != 0u) {
        return 1;
    }

    args.r[0] = rd32(e);
    args.r[1] = (u32)param_2;
    args.r[2] = (u32)param_3;
    f1 = tc_call(0x8c0bae40u, &args);
    if (f1 == 0u) {
        return 0;
    }

    args.r[0] = rd32(e);
    args.r[1] = e + 0x10u;
    if (tc_call(0x8c0baeaau, &args) != 0u) {
        return 0;
    }
    return 1;
}
