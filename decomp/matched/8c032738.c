#include "tc_rt.h"

u32 fn_8c032738(void)
{
    TcArgs args = { { 0x8c09fabc, 0x8c0a61bc, 0x8c0d3ddc, 0x00002c00 }, { 0 }, { 0x00000058 } };
    u32 r0;

    r0 = tc_call(0x8c032610, &args);
    if (r0 == 0) {
        return 0;
    }

    args.r[0] = 0x00019000;
    r0 = tc_call(0x8c04f0cc, &args);
    wr32(0x8c0a61c0, r0);
    return 0x0001bc00;
}
