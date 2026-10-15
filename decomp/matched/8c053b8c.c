#include "tc_rt.h"

u32 fn_8c053b8c(void)
{
    u32 p;
    TcArgs args = {0};

    p = rd32(0x8c0a77f0u);
    if (p == 0) {
        return 0;
    }
    wr32(0x8c0fc438u, rd32(p + 4));
    p = rd32(0x8c0a77f0u);
    if (rd32(p + 8) == 0) {
        p = rd32(0x8c0a77f0u);
        wr32(p + 8, 640);
    }
    p = rd32(0x8c0a77f0u);
    wrf32(0x8c0fc430u, (f32)(s32)rd32(p + 8));
    p = rd32(0x8c0a77f0u);
    if (rd32(p + 0xc) == 0) {
        p = rd32(0x8c0a77f0u);
        wr32(p + 0xc, 480);
    }
    p = rd32(0x8c0a77f0u);
    wrf32(0x8c0fc434u, (f32)(s32)rd32(p + 0xc));
    p = rd32(0x8c0a77f0u);
    args.r[1] = rd32(p);
    return tc_call(0x8c053a90u, &args);
}
