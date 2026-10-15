#include "tc_rt.h"

void fn_8c061ad4(u32 param_r4)
{
    TcArgs args = {0};
    u32 r15;
    u32 i;

    /* mov.l 0x8c061adc,r0 : r0 = 0x8c061a7c */
    /* bra 0x8c061630 with _fmov.s fr12,@-r15 in the delay slot (runs first) */
    r15 = 0x8cffe000u - 4u;
    wrf32(r15, sh4_fr(12));

    /* Tail call: r4 is passed through, r0 = 0x8c061a7c. */
    args.r[0] = param_r4;
    args.rlo[0] = 0x8c061a7cu;
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(r15 + 4u * i);
    }
    tc_call(0x8c061630u, &args);
}
