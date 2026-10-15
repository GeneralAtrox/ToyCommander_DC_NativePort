#include "tc_rt.h"

void fn_8c03579c(s32 param_1, u32 param_2)
{
    u32 base;
    TcArgs args = {{0}, {0}};
    u32 saved_global;
    u32 r11;
    u32 ret;

    base = (u32)param_1;
    saved_global = rd32(0x8c0fcfe0);
    r11 = rd32(base + 264);

    args.r[0] = base;
    args.r[1] = param_2;
    ret = tc_call(0x8c0104fe, &args);
    args.r[1] = ret;

    if ((param_2 & 1) != 0) {
        wr32(0x8c0fcfe0, rd32(base + 0x78));
        args.r[0] = r11;
        tc_call(0x8c05b6ce, &args);
        wr32(0x8c0fcfe0, rd32(base + 0x7c));
        args.r[0] = r11;
        tc_call(0x8c05b87c, &args);
    }

    if ((param_2 & 2) != 0) {
        args.r[0] = 0;
        tc_call(0x8c053f54, &args);
        tc_call(0x8c025ca0, &args);
        if ((rd32(base + 100) & 0x10) == 0) {
            args.r[0] = base + 164;
            tc_call(0x8c045d54, &args);
        }
        wr32(0x8c0fcfe0, rd32(base + 0x80));
        args.r[0] = r11;
        tc_call(0x8c05d362, &args);
        wr32(base + 100, rd32(base + 100) | 0x01000000);
    }

    wr32(0x8c0fcfe0, saved_global);
}
