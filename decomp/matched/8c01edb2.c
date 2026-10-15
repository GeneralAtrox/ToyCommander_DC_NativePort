#include "tc_rt.h"

void fn_8c01edb2(s32 param_1, u32 param_r5)
{
    u32 r4;
    u32 off;
    u32 q;
    u32 iv;
    u32 r2;
    u32 r3;
    TcArgs args = {0};

    r4 = (u32)param_1;
    if (r4 == 0xffffffffu) {
        r4 = rd32(0x8c0a72bcu);
    }
    off = (r4 - 1u) << 2;
    q = rd32(rd32(0x8c0c78a0u) + 456u);
    iv = rd32(q + off);
    r2 = rd32(iv + 0x108u);
    wr32(0x8cffdff4u, r2);
    r3 = rd32(rd32(iv + 0x100u));
    if ((s32)r3 >= 2) {
        args.r[0] = r2;
        args.r[1] = param_r5;
        (void)tc_call(0x8c062c48u, &args);
        r2 = rd32(iv + 0x68u) | 0x10u;
        wr32(iv + 0x68u, r2);
        r3 = rd32(iv + 0x64u);
        if ((r3 & 0x10u) == 0u) {
            args.r[0] = iv + 0xa4u;
            args.r[1] = param_r5;
            (void)tc_call(0x8c04472au, &args);
        }
    }
}
