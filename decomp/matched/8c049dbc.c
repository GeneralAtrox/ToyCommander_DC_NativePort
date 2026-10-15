#include "tc_rt.h"

void fn_8c049dbc(void)
{
    u32 r3;

    r3 = rd32(0x8c0d9044u);
    if (r3 != 0u) {
        wr32(0x8c0d9060u, 1u);
    }
}
