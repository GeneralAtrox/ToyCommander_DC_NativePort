#include "tc_rt.h"

static void call_8c07cf76(u32 p1, u32 p2, u32 p3)
{
    TcArgs args = {0};
    args.r[0] = p1;
    args.r[1] = p2;
    args.r[2] = p3;
    (void)tc_call(0x8c07cf76u, &args);
}

void fn_8c05a6bc(s32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 base = (u32)param_1;
    u32 ret;
    u32 flags;
    s32 i;

    args.r[0] = base;
    args.r[1] = 0x70000008u;
    ret = tc_call(0x8c077ab2u, &args);
    if (ret == 0) {
        return;
    }
    if (rd32(ret + 0x5a0u) != (u32)param_2) {
        return;
    }

    flags = rd32(base + 0x60u);
    wr32(base + 0x60u, flags & 0xfffffffeu);

    call_8c07cf76(base, 0x70000008u, param_3);
    call_8c07cf76(base, 0x70000009u, param_3);
    call_8c07cf76(base, 0x7000000au, param_3);
    call_8c07cf76(base, 0x7000000bu, param_3);
    call_8c07cf76(base, 0x7000000cu, param_3);
    call_8c07cf76(base, 0x7000000du, param_3);
    call_8c07cf76(base, 0x7000000eu, param_3);
    call_8c07cf76(base, 0x7000000fu, param_3);
    call_8c07cf76(base, 0x70000010u, param_3);
    call_8c07cf76(base, 0x70000011u, param_3);
    call_8c07cf76(base, 0x70000008u, param_3);
    call_8c07cf76(base, 0x70000012u, param_3);

    i = 0x70000013;
    do {
        call_8c07cf76(base, (u32)i, param_3);
        call_8c07cf76(base, (u32)(i + 1), param_3);
        i = i + 2;
    } while (i < 0x7000002d);

    flags = rd32(base + 0x60u);
    wr32(base + 0x60u, flags | 1u);
}
