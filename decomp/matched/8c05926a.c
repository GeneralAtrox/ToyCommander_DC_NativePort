#include "tc_rt.h"

void fn_8c05926a(s32 param_1)
{
    TcArgs args = {0};
    u32 a;
    u32 b;

    /* mov r4 = param_1; jsr 8c068320(param_1 + 0x400) */
    args.r[0] = (u32)param_1 + 0x400u;
    b = tc_call(0x8c068320u, &args);
    if (b > 2u) {
        a = (u32)param_1 + 0x400u;
        wr32(0x8cffdff0u, a);
        args.r[0] = a;
        args.s[0] = a;
        b = tc_call(0x8c068320u, &args);
        if (rd8(a + b - 1u) != 0x5cu) {
            args.r[0] = (u32)param_1 + 0x400u;
            args.r[1] = 0x8c0a09b0u;
            (void)tc_call(0x8c0682e4u, &args);
        }
    }
    args.rlo[0] = (u32)param_1;
    args.rlo[1] = (u32)param_1 + 0x400u;
    (void)tc_call(0x8c067e88u, &args);
    args.r[0] = (u32)param_1;
    args.r[1] = (u32)param_1 + 0x300u;
    (void)tc_call(0x8c0682e4u, &args);
    return;
}
