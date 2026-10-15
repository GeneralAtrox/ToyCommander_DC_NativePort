#include "tc_rt.h"

s32 fn_8c05b804(s32 param_1)
{
    TcArgs args = {{0}};
    u32 self;
    u32 a;
    u32 r;
    u32 r11;
    u32 r12;
    u32 r13;

    self = (u32)param_1;
    a = rd32(self + 0x34);
    args.r[0] = a + rd32(a + 0x4);
    r11 = tc_call(0x8c05b7d8u, &args);

    a = rd32(self + 0x34);
    r12 = rd32(a + 0x38);
    r13 = rd32(a + 0x3c);
    r13 = r13 + a;
    while ((s32)r12 > 0) {
        args.r[0] = r13;
        r = tc_call(0x8c05b7d8u, &args);
        r12 = r12 - 1;
        r11 = r11 + r;
        r13 = r13 + r;
    }

    a = rd32(self + 0x34);
    r = rd32(a + 0x40);
    r11 = r11 + r * 0x30u;
    return (s32)r11;
}
