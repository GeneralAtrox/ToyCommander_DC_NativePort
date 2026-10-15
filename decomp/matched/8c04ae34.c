#include "tc_rt.h"

void fn_8c04ae34(void)
{
    TcArgs args = {0};
    s32 r13;

    tc_call(0x8c04a676, &args);
    r13 = 0;
    do {
        args.r[0] = (u32)r13;
        tc_call(0x8c04ad00, &args);
        r13 = r13 + 1;
        args.r[0] = (u32)r13;
        tc_call(0x8c04ad00, &args);
        r13 = r13 + 1;
    } while (r13 < 0x40);
}
