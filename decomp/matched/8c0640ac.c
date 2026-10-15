#include "tc_rt.h"

void fn_8c0640ac(void)
{
    u32 r4;
    TcArgs args = {0};

    r4 = rd32(0x8c0fd670);
    if (r4 != 0) {
        args.r[0] = r4;
        (void)tc_call(0x8c04f102, &args);
    }
    wr32(0x8c0fd670, 0);
    r4 = rd32(0x8c0fd674);
    if (r4 != 0) {
        args.r[0] = r4;
        (void)tc_call(0x8c04f102, &args);
    }
    wr32(0x8c0fd674, 0);
    wr32(0x8c0a84b4, 0);
    wr32(0x8c0a84b8, 0);
}
