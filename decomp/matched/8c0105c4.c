#include "tc_rt.h"

void fn_8c0105c4(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 a = rd32(p + 0x108);
    u32 b = rd32(p + 0x10c);
    TcArgs args = {0};
    u32 u;

    if (rd32(b + 0x6c) != 0) {
        if (rd32(rd32(p + 0x100)) != 10) {
            if ((s32)rd32(b + 0x74) > 0) {
                args.r[0] = p;
                args.r[1] = b;
                (void)tc_call(0x8c010536, &args);
                return;
            }
        }
    }

    wr32(p + 0x64, rd32(p + 0x64) | 0x1000);
    wr32(b + 0x70, 0);
    args.r[0] = 744;
    args.r[1] = b;
    u = tc_call(0x8c0104ce, &args);
    args.r[0] = 30;
    args.r[1] = u;
    (void)tc_call(0x8c050fe8, &args);
    wr32(a + 0x38, u);
}
