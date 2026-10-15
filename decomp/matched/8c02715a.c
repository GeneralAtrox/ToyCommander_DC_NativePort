#include "tc_rt.h"

void fn_8c02715a(u32 param_1)
{
    TcArgs args = {{0}};

    if (rd32(0x8c0a5e08u) != 0) {
        for (;;) {
            args.r[0] = param_1;
            args.s[0] = 0x8c09f878u;
            args.s[1] = rd32(0x8c0d21ccu);
            (void)tc_call(0x8c06829c, &args);
            args.r[0] = param_1;
            if (tc_call(0x8c04d07a, &args) == 0) {
                break;
            }
            wr32(0x8c0d21ccu, rd32(0x8c0d21ccu) + 1);
        }
        wr32(0x8c0a5e08u, 0);
    }
    args.r[0] = param_1;
    args.s[0] = 0x8c09f878u;
    args.s[1] = rd32(0x8c0d21ccu);
    (void)tc_call(0x8c06829c, &args);
}
