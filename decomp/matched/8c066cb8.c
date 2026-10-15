#include "tc_rt.h"

u32 fn_8c066cb8(s32 param_1, u32 param_2, u32 param_3, u32 param_4, s32 param_5)
{
    TcArgs args = {0};
    u32 base;
    u32 p;
    u32 q;
    u32 r;

    base = 0x8c0a88bcu + (u32)param_1 * 24u;
    if (param_5 < (s32)rd32(base + 4)) {
        return 1;
    }
    wr8(base + 16, 1);
    wr8(base + 17, 0);
    wr8(base + 18, (u8)param_2);
    wr8(base + 19, (u8)param_3);
    wr8(base + 20, 0);
    p = rd32(0x8c0a76c4u);
    q = rd32(0x8c0a891cu);
    wr32(base + 12, p + q);
    wr32(base + 8, param_4);
    wr32(base + 4, (u32)param_5);
    if (rd32(0x8c0a891cu) != 0) {
        return 1;
    }
    args.r[0] = rd32(base);
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = param_4;
    r = tc_call(0x8c0bae40u, &args);
    if (r == 0) {
        return 0;
    }
    args.r[0] = rd32(base);
    args.r[1] = base + 16;
    r = tc_call(0x8c0baeaau, &args);
    if (r != 0) {
        return 0;
    }
    return 1;
}
