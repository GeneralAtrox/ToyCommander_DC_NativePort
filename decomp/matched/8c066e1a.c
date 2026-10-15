#include "tc_rt.h"

void fn_8c066e1a(s32 param_1)
{
    u32 entry = 0x8c0a88bc + (u32)param_1 * 0x18u;
    TcArgs args = { { 0, 0, 0, 0 }, { 0, 0, 0, 0, 0, 0, 0, 0 } };

    wr32(entry + 0x8, 0);
    wr32(entry + 0xc, 0);
    wr32(entry + 0x4, 0);
    args.r[0] = rd32(entry);
    (void)tc_call(0x8c0baed8u, &args);
}
