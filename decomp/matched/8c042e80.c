#include "tc_rt.h"

s32 fn_8c042e80(s32 param_1)
{
    u32 scaled;
    u32 ret;
    u32 base;
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };

    scaled = (u32)param_1 * 44u;
    base = rd32(0x8c0c73d4);
    args.r[0] = scaled;
    ret = tc_call(0x8c04f0cc, &args);
    wr32(base, ret);
    if (rd32(rd32(0x8c0c73d4)) == 0) {
        return 0;
    }
    base = rd32(0x8c0c73d4);
    wr32(base + 0x4, 0);
    base = rd32(0x8c0c73d4);
    wr32(base + 0x8, rd32(base));
    wr32(rd32(0x8c0c73d4) + 0xc, 0);
    wr32(rd32(0x8c0c73d4) + 0x14, 0);
    wr32(rd32(0x8c0c73d4) + 0x10, (u32)param_1);
    base = rd32(0x8c0c73d4);
    args.r[0] = rd32(base);
    args.r[1] = scaled;
    tc_call(0x8c04eed8, &args);
    return (s32)scaled;
}
