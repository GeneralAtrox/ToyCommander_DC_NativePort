#include "tc_rt.h"

s32 fn_8c065df6(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5, u32 param_6, u32 param_7)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 r13;
    s32 count;
    u32 r11;
    u32 type;
    u32 result;

    r11 = 0;
    r13 = param_1;
    if (r13 == 0) {
        return 0;
    }
    count = (s32)rd32(r13);
    r13 += 4;
    while (count > 0) {
        type = rd32(r13);
        r13 += 4;
        if (type != 1u && type != 2u && type != 4u && type != 5u) {
            break;
        }
        args.r[0] = r13;
        args.r[1] = param_2;
        args.r[2] = param_3;
        args.r[3] = param_4;
        /* Stack arguments of the call: s0 = param_5, s1 = param_6, s2 = param_7 (asm 8c065e3c..8c065e46). */
        args.s[0] = param_5;
        args.s[1] = param_6;
        args.s[2] = param_7;
        result = tc_call(0x8c06419cu, &args);
        if (result != 0) {
            r11 = result;
        }
        r13 += 140;
        count--;
    }
    return (s32)r11;
}
