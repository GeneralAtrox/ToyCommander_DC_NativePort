#include "tc_rt.h"

u32 fn_8c014ba6(u32 param_1)
{
    TcArgs args = {{0}};
    u32 r13 = param_1;
    u32 r4 = rd32(0x8c0a76c4u) - rd32(r13 + 4u);
    u32 r2;
    u32 r3;

    if (r4 == 0 && rd32(r13 + 8u) == 0) {
        return 0;
    }

    r2 = rd32(r13 + 8u);
    r3 = rd32(r13);
    r4 = r4 * r2;
    r3 = r3 + r4;
    wr32(r13, r3);
    r2 = rd32(0x8c0a76c4u);
    wr32(r13 + 4u, r2);

    args.r[0] = r13;
    return tc_call(0x8c014b36u, &args);
}
