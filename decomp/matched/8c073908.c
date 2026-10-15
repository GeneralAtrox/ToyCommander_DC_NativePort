#include "tc_rt.h"

void fn_8c073908(s32 param_1)
{
    s32 n;
    s32 i;
    u32 addr;
    u32 ret1;
    TcArgs args;

    n = (s32)rd32(0x8c111fe0u);
    if (n >= 10) {
        return;
    }

    i = 1;
    if (1 < n) {
        do {
            addr = 0x8c111ef0u + 0x18u * (u32)i + 0x14u;
            if (rd32(addr) == (u32)param_1) {
                return;
            }
            i = i + 1;
        } while (i < n);
    }

    args.r[0] = (u32)param_1;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.rlo[0] = 0u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    ret1 = tc_call(0x8c04ea84u, &args);

    n = (s32)rd32(0x8c111fe0u);
    addr = 0x8c111ef0u + 0x18u * (u32)n;

    args.r[0] = (u32)param_1;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    args.rlo[0] = addr;
    args.rlo[1] = ret1;
    args.rlo[2] = addr;
    args.rlo[3] = 0x8c067e88u;
    (void)tc_call(0x8c067e88u, &args);

    n = (s32)rd32(0x8c111fe0u);
    addr = 0x8c111ef0u + 0x18u * (u32)n;
    wr32(addr + 0x14u, (u32)param_1);

    n = (s32)rd32(0x8c111fe0u);
    wr32(0x8c111fe0u, (u32)n + 1u);
}
