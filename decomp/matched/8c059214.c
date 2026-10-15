#include "tc_rt.h"

void fn_8c059214(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 flag = rd32(base + 0x598u);
    TcArgs args = { { 0u }, { 0.0f }, { 0u } };

    if (flag == 0x70000008u) {
        args.r[0] = rd32(base + 0x550u);
        args.r[1] = 0x70000008u;
        args.r[2] = 0x00010000u;
        (void)tc_call(0x8c0771b2u, &args);
        args.r[0] = rd32(base + 0x550u);
        args.r[1] = 0x70000009u;
        args.r[2] = 0x00010000u;
        (void)tc_call(0x8c0771d0u, &args);
        return;
    }
    args.r[0] = rd32(base + 0x550u);
    args.r[1] = 0x70000008u;
    args.r[2] = 0x00010000u;
    (void)tc_call(0x8c0771d0u, &args);
    args.r[0] = rd32(base + 0x550u);
    args.r[1] = 0x70000009u;
    args.r[2] = 0x00010000u;
    (void)tc_call(0x8c0771b2u, &args);
}
