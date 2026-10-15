#include "tc_rt.h"

void fn_8c07b5ca(s32 param_1, s32 param_2)
{
    u32 r11 = (u32)param_1;
    u32 r10 = (u32)param_2;
    u32 r13;
    s32 r12;

    r13 = rd32(r11 + 0x70);
    r12 = (s32)rd32(r11 + 0x6c);
    if (r12 > 0) {
        do {
            if (rd32(r13) == r10) {
                TcArgs a = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 }, { 0, 0, 0, 0 } };
                a.r[0] = r11;
                a.r[1] = r10;
                (void)tc_call(rd32(r13 + 4), &a);
            }
            r12 = r12 - 1;
            r13 = r13 + 8;
        } while (r12 > 0);
    }
}
