#include "tc_rt.h"

void fn_8c049dce(void)
{
    u32 r1;

    r1 = rd32(0x8c0d9044u);
    if (r1 != 0u) {
        wr32(0x8c0d9060u, 0u);
    }
}
