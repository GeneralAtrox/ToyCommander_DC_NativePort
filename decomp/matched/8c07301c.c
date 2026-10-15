#include "tc_rt.h"

void fn_8c07301c(void)
{
    u32 r0;

    r0 = rd32(0x8c0a7788u);
    if (r0 == 2u) {
        wr32(0x8c0a7798u, 1u);
    }
}
