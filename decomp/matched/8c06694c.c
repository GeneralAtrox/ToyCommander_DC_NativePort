#include "tc_rt.h"

s32 fn_8c06694c(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 ret = 0;
    u32 idx;
    u32 q;
    TcArgs args = {0};

    if (rd32(0x8c0a88b8u) != 0 || rd32(p + 8) != 0) {
        if (rd32(0x8c0fc48cu) != 0) {
            return 0;
        }
        wr32(0x8c0a88b8u, 0);
        wr32(p + 8, 0);
    }

    args.r[0] = p;
    tc_call(0x8c066adau, &args);

    if (rd32(0x8c0fc48cu) == 0) {
        q = 0x8c0fd7c8u;
        for (idx = 0; idx < 4; idx++, q += 0x30) {
            if (rd32(q + 0x28) != 0 && rd32(q + 4) != 0) {
                wr32(p + 4, 3);
                wr32(p + 8, rd32(q + 4));
                wr32(p + 0xc, idx);
                ret = 1;
                break;
            }
        }
    } else {
        wr32(p + 4, 2);
        wr32(p + 8, rd32(0x8c0fc48cu));
        ret = 1;
    }

    if (ret != 0) {
        wr32(0x8c0a88b8u, 1);
    }
    return (s32)ret;
}
