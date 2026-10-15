#include "tc_rt.h"

void fn_8c049500(s32 param_1)
{
    u32 r13;
    u32 iVar2;
    u32 r3;
    u32 r4;
    u32 r0;
    TcArgs args = {0};

    r13 = (u32)param_1 - 1u;
    r13 = r13 << 2;
    iVar2 = rd32(rd32(rd32(0x8c0c78a0u) + 456u) + r13);

    args.r[0] = 596u + iVar2;
    args.r[1] = 284u + iVar2;
    args.r[2] = 312u;
    (void)tc_call(0x8c04efa8u, &args);

    r3 = rd32(iVar2 + 600u);
    if ((r3 & 4u) != 0u) {
        r0 = rd32(iVar2 + 100u);
        if ((r0 & 0x20u) != 0u) {
            r4 = rd32(iVar2 + 264u);
            r3 = rd32(r4 + 276u);
            r3 = r3 | 4u;
            wr32(r4 + 276u, r3);
        }
    }
}
