#include "tc_rt.h"

void fn_8c052218(u32 param_1)
{
    TcArgs args = {{0}, {0}, {0}};
    u32 r2;

    if (param_1 == 0 || rd32(param_1) == 0) {
        (void)tc_call(0x8c052196, &args);
        return;
    }
    wr8(0x8c0a7712, (u8)(rd8(0x8c0a7712) & 0x3f));
    wr8(0x8c0a7722, (u8)(rd8(0x8c0a7722) & 0x3f));
    wr8(0x8c0a7732, (u8)(rd8(0x8c0a7732) & 0x3f));
    wr8(0x8c0a7752, (u8)(rd8(0x8c0a7752) & 0x3f));
    wr8(0x8c0a7742, (u8)(rd8(0x8c0a7742) & 0x3f));
    wr32(0x8cffdff0, param_1);
    if (rd32(0x8c0a7788) == 2) {
        args.r[0] = param_1 + 0x1c;
        (void)tc_call(0x8c06b9ac, &args);
    }
    wr32(0x8cffdff0, param_1);
    if (rd32(0x8c0a7788) == 2) {
        r2 = rd32(param_1 + 0x4);
        wr32(0x8cffdfec, r2);
        args.s[0] = r2;
        (void)tc_call(0x8c06ba08, &args);
        wr32(0x8cffdff0, param_1);
        if (rd32(0x8c0a7788) == 2) {
            args.r[0] = rd32(param_1 + 0x10);
            (void)tc_call(0x8c06b994, &args);
        }
    }
    wr32(0x8c0fc13c, param_1);
}
