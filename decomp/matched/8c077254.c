#include "tc_rt.h"

void fn_8c077254(s32 param_1)
{
    u32 r13;
    u32 flag;
    TcArgs args = {0};

    flag = rd32(0x8c0fc48c);
    if ((flag & 3) != 0) {
        r13 = (u32)param_1;
        if (r13 == rd32(0x8c1128c8)) {
            (void)tc_call(0x8c077da8, &args);
        }
        wr32(r13 + 0x5c, rd32(r13 + 0x5c) | 0x400u);
        wr32(0x8c1128cc, 1);
    }
}
