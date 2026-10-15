#include "tc_rt.h"

void fn_8c0614e0(u32 param_1)
{
    /* frchg ... rts/_frchg: the two frchg swap the banks back, so the stores
       read the back-bank (xf) registers as they were on entry. */
    u32 r4 = param_1 + 0x2cu;

    wrf32(r4, sh4_xf(12));
    r4 -= 4u;
    wrf32(r4, sh4_xf(13));
    r4 -= 4u;
    wrf32(r4, sh4_xf(14));
    r4 -= 4u;
    wrf32(r4, sh4_xf(0));
    r4 -= 4u;
    wrf32(r4, sh4_xf(4));
    r4 -= 4u;
    wrf32(r4, sh4_xf(8));
    r4 -= 4u;
    wrf32(r4, sh4_xf(1));
    r4 -= 4u;
    wrf32(r4, sh4_xf(5));
    r4 -= 4u;
    wrf32(r4, sh4_xf(9));
    r4 -= 4u;
    wrf32(r4, sh4_xf(2));
    r4 -= 4u;
    wrf32(r4, sh4_xf(6));
    r4 -= 4u;
    wrf32(r4, sh4_xf(10));
}
