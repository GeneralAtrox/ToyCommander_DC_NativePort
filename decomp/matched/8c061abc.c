#include "tc_rt.h"

void fn_8c061abc(u32 param_r4)
{
    TcArgs args = {0};

    /* _fmov.s fr12,@-r15: delay slot, runs before the bra below */
    wrf32(0x8cffe000u - 4u, sh4_fr(12));

    /* mov.l 0x8c061ac4,r0 = 0x8c061a48; bra 0x8c061630 (tail call, r15 already decremented) */
    args.r[0] = param_r4;
    args.rlo[0] = 0x8c061a48u;
    (void)tc_call(0x8c061630u, &args);
}
