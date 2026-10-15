#include "tc_rt.h"

static u32 call3(u32 target, u32 a, u32 b, u32 c)
{
    TcArgs args = { { a, b, c, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(target, &args);
}

s32 fn_8c04cfac(u32 param_1, s32 param_2, u32 param_3)
{
    u32 r12 = param_3;
    u32 r9 = (u32)param_2;
    s32 r11 = 0;

    if (rd32(0x8c0a7588u) == 0) {
        if (rd32(0x8c0a758cu) == 0) {
            if (r12 > 0x8000u) {
                do {
                    r11 += (s32)call3(0x8c06f0f4u, param_1, r9, 0x8000u);
                    r12 -= 0x8000u;
                    r9 += 0x8000u;
                } while (r12 > 0x8000u);
            }
            if (r12 != 0) {
                r11 += (s32)call3(0x8c06f0f4u, param_1, r9, r12);
            }
        } else {
            r11 = (s32)call3(0x8c04da28u, param_1, (u32)param_2, r12);
        }
    } else {
        r11 = (s32)call3(0x8c04e516u, param_1, (u32)param_2, r12);
    }
    return r11;
}
