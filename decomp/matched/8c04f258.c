#include "tc_rt.h"

void fn_8c04f258(s32 param_1)
{
    TcArgs args = {0};
    u32 global = 0x8c0dfc58u;
    u32 r0;

    if (param_1 != 0) {
        wr32(global, (u32)param_1);
    }
    do {
        do {
            args.r[0] = rd32(global);
            r0 = tc_call(0x8c04f21au, &args);
        } while (r0 == 0);
        r0 = tc_call(0x8c04f1cau, &args);
    } while (r0 == 0);
}
