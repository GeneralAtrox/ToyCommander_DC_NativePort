#include "tc_rt.h"

u32 fn_8c04bfe0(void)
{
    TcArgs args = {0};
    u32 r0;
    u32 r4;

    r0 = tc_call(0x8c06bbf0, &args);
    args.r[0] = r0;
    r0 = tc_call(0x8c06bbfc, &args);
    if (r0 == 257) {
        r4 = 0;
    } else {
        r4 = 0x78;
    }
    return r4;
}
