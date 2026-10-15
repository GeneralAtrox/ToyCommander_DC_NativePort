#include "tc_rt.h"

void fn_8c050fe8(u32 param_2, s32 param_3)
{
    TcArgs args = {0};
    u32 r13 = (u32)param_3;
    u32 r12 = param_2;
    u32 p;
    u32 k;

    args.r[0] = r13;
    args.r[1] = 0x2e8;
    (void)tc_call(0x8c04eed8, &args);

    wrf32(r13 + 0x14, 1.0f);
    p = r13 + 0x18;
    if (r12 != 0) {
        k = 0;
        do {
            k = k + 1;
            wrf32(p + 0x14, 1.0f);
            p = p + 0x18;
        } while (k < r12);
    }
}
