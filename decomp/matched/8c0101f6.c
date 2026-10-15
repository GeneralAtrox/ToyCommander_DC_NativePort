#include "tc_rt.h"

s32 fn_8c0101f6(void)
{
    TcArgs args = {{0}, {0}};
    u32 r4;
    u32 r13;

    r4 = tc_call(0x8c010080, &args);
    r13 = 0;
    if (r4 == 0) {
        return 0;
    }
    r13 = r4;
    args.r[0] = r4;
    r4 = tc_call(0x8c010128, &args);
    if (r4 == 0) {
        return 0;
    }
    r13 += r4;
    return (s32)r13;
}
