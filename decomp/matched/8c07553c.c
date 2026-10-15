#include "tc_rt.h"

void fn_8c07553c(void)
{
    u32 p = 0x8c1128a8u;
    u32 q = 0x8c0fce08u;
    u32 a = rd32(p);
    wr32(a, sh4_r(14));
    sh4_set_r(14, rd32(q));
    wr32(p, q);
}
