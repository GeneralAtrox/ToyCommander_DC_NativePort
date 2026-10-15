#include "tc_rt.h"

u32 fn_8c049de0(void)
{
    u32 r0;

    r0 = rd32(0x8c0d905cu);
    r0 = (r0 == 0xFFFFFFFFu) ? 1u : 0u;
    r0 = r0 ^ 1u;
    return r0;
}
