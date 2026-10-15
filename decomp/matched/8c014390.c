#include "tc_rt.h"

void fn_8c014390(void)
{
    u32 r13;
    TcArgs args = { { 0 } };

    r13 = rd32(0x8c0c6c08u);
    if ((s32)r13 > 0) {
        args.r[0] = ((6u - r13) << 2) + 0x8c0c6bf0u;
        args.r[1] = r13 << 2;
        (void)tc_call(0x8c04eed8u, &args);
        wr32(0x8c0c6c08u, 0u);
    }
}
