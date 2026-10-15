#include "tc_rt.h"

void fn_8c019e60(s32 param_1, s32 param_2)
{
    TcArgs args = {0};
    TcArgs args2 = {0};
    u32 r;

    tc_call(0x8c049cd6u, &args);
    if (param_2 == -1 || param_1 == -1) {
        wr32(0x8c0a4110u, (rd32(0x8c0a4110u) | 0x40u) & 0xffffffefu);
    } else {
        args2.r[0] = (u32)param_1;
        args2.r[1] = (u32)param_2;
        r = tc_call(0x8c027ddc, &args2);
        if (r != 0) {
            wr32(0x8c0a4110u, (rd32(0x8c0a4110u) | 0x4u) & 0xffffffefu);
        }
    }
}
