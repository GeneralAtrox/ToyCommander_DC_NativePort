#include "tc_rt.h"

void fn_8c023234(s32 param_1, s32 param_2, u32 param_3, u32 param_4, s32 param_5, u32 param_6)
{
    s32 r11;
    s32 r5;
    s32 iv;
    u32 r6;
    u32 r8;
    u32 p;
    u32 k;
    u32 r0;
    TcArgs args = {0};

    r11 = param_1;
    r5 = param_2;
    if (param_1 == 9) {
        r5 = 2;
        r11 = 8;
    }
    iv = (s32)(((u32)r11 << 3) + (u32)r5 - 1u);
    if (iv >= 0x58) {
        return;
    }
    r8 = (u32)iv * 0x50u;
    wr32(0x8c0a5b78u, (u32)iv);
    p = 0x8c0c902cu + r8;
    wr32(p, param_3);
    wr32(p + 4u, param_4);
    r6 = param_3;
    if (r5 < 7 && r11 < 8) {
        wr32(p + 0x4cu, param_6);
        wr32(p + 0x24u, param_6);
        r6 = 3u;
        args.r[0] = p + 0x38u;
        args.r[1] = rd32(0x8c0d35dcu + (((u32)r11 + 430u) << 2));
        args.r[2] = r6;
        args.r[3] = param_4;
        tc_call(0x8c068370u, &args);
    } else {
        wr32(p + 0x24u, 600000u);
        wr32(p + 0x4cu, param_6);
        wr8(p + 0x38u, 0x2e);
        wr8(p + 0x39u, 0x2e);
        wr8(p + 0x3au, 0x2e);
        wr8(p + 0x3bu, 0);
    }
    wr8(p + 0x3bu, 0);

    /* do-while loop, k = 4, 12 */
    k = 4u;
    do {
        wr32(p + 0x24u + k, 600000u);
        wr8(p + 0x38u + k, 0x2e);
        wr8(p + 0x39u + k, 0x2e);
        wr8(p + 0x3au + k, 0x2e);
        wr8(p + 0x3bu + k, 0);
        k += 4u;
        wr32(p + 0x24u + k, 600000u);
        wr8(p + 0x38u + k, 0x2e);
        wr8(p + 0x39u + k, 0x2e);
        wr8(p + 0x3au + k, 0x2e);
        wr8(p + 0x3bu + k, 0);
        k += 4u;
    } while (k < 20u);

    if (param_5 > 0) {
        args.r[0] = (u32)param_5;
        args.r[1] = 20u;
        args.r[2] = r6;
        args.r[3] = param_4;
        r0 = tc_call(0x8c040e98u, &args);
        wr32(0x8c0c9034u + r8, r0);
    }
}
