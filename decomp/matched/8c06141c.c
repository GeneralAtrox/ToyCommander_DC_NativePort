#include "tc_rt.h"

void fn_8c06141c(u32 param_1)
{
    u32 r4 = param_1 + 0x20;

    /* frchg at entry: fr0-fr15 now name the entry xf bank. */
    wrf32(r4, sh4_xf(0));
    r4 -= 4;
    wrf32(r4, sh4_xf(4));
    r4 -= 4;
    wrf32(r4, sh4_xf(8));
    r4 -= 4;
    wrf32(r4, sh4_xf(1));
    r4 -= 4;
    wrf32(r4, sh4_xf(5));
    r4 -= 4;
    wrf32(r4, sh4_xf(9));
    r4 -= 4;
    wrf32(r4, sh4_xf(2));
    r4 -= 4;
    wrf32(r4, sh4_xf(6));
    r4 -= 4;
    wrf32(r4, sh4_xf(10));
    /* rts with frchg in its delay slot: the second swap restores the bank state. */
}
