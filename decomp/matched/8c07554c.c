#include "tc_rt.h"

void fn_8c07554c(void)
{
    u32 r4 = 0x8c1128a8u;
    u32 r2 = 0x8c0fce0cu;
    u32 r3;
    u32 r14 = sh4_r(14);

    r3 = rd32(r4);
    wr32(r3, r14);
    r3 = r2;
    r14 = rd32(r2);
    wr32(r4, r2);
    sh4_set_r(14, r14);
}
