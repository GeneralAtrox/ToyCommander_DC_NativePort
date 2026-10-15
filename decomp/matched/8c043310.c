#include "tc_rt.h"

u32 fn_8c043310(void)
{
    TcArgs args = {0};
    u32 r13 = rd32(0x8c0c78a0);
    u32 r2 = rd32(r13 + 0xcc);

    if (r2 != 0) {
        args.r[0] = rd32(r13 + 0xcc);
        tc_call(0x8c04f102, &args);
        wr32(rd32(0x8c0c78a0) + 0xd0, 0);
        return 1;
    }
    return 0;
}
