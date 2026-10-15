#include "tc_rt.h"

void fn_8c026c18(void)
{
    u32 base = rd32(0x8c0c78a0u);
    u32 idx = rd32(0x160u + base);
    TcArgs args = {0};

    args.r[0] = rd32(0x16cu + base);
    args.r[1] = rd32(0x168u + base) + (idx << 2);
    args.r[2] = rd32(0x164u + base);

    tc_call(0x8c04efa8u, &args);
}
