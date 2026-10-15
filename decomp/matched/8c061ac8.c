#include "tc_rt.h"

void fn_8c061ac8(u32 param_r4)
{
    TcArgs args = {0};
    u32 r0 = 0x8c061a60u;

    /* _fmov.s fr12,@-r15: delay slot of the bra, so it runs before the call */
    wrf32(0x8cffe000u - 4u, sh4_fr(12));

    /* bra 0x8c061630 (tail call) */
    args.r[0] = param_r4;
    args.rlo[0] = r0;
    (void)tc_call(0x8c061630u, &args);
}
