#include "tc_rt.h"

void fn_8c06339e(s32 param_1)
{
    TcArgs args = {0};
    u32 base = (u32)param_1;

    args.r[0] = base + 0x78u;
    args.r[1] = base + 0x24u;
    args.r[2] = base + 0x6cu;
    (void)tc_call(0x8c062d5au, &args);
}
