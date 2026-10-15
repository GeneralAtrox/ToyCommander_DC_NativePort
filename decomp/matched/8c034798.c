#include "tc_rt.h"

void fn_8c034798(s32 param_1)
{
    TcArgs args = {0};
    u32 r13;
    u32 r12;

    r13 = rd32((u32)param_1 + 0x108u);
    r12 = r13 + 0x54u;

    args.r[0] = r13 + 0x78u;
    args.r[1] = r13;
    args.r[2] = r12;
    (void)tc_call(0x8c06315au, &args);

    args.r[0] = r12;
    (void)tc_call(0x8c034768u, &args);

    wr32(r13 + 0x10cu, 0);
    wr32(r13 + 0x110u, 0);
}
