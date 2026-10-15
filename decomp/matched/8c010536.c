#include "tc_rt.h"

void fn_8c010536(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 r11;
    u32 r13;
    u32 saved_r0;
    u32 r5;
    u32 r7;
    s32 r4;
    TcArgs args = { { 0u, 0u, 0u, 0u }, { 0.0f } };

    r11 = rd32(p + 0x108);
    r13 = rd32(p + 0x10c);
    wr32(r13 + 0x70, 0);
    if (rd32(r13 + 0x6c) == 0) {
        wr32(r11 + 0x38, 0);
        return;
    }

    wr32(p + 0x64, rd32(p + 0x64) | 0x800u);

    args.r[0] = 0x938u;
    saved_r0 = tc_call(0x8c0104ce, &args);

    r4 = (s32)rd32(r13 + 0x74);
    if (r4 > 0) {
        args.r[0] = (u32)r4;
        r5 = tc_call(0x8c040fae, &args);
    } else {
        r5 = 0;
    }

    wr32(r13 + 0x78, 0);
    r7 = rd32(0x8c0a76c4);

    args.r[0] = r11;
    args.r[1] = saved_r0;
    args.r[2] = r5;
    args.r[3] = r7;
    tc_call(0x8c0506fc, &args);
}
