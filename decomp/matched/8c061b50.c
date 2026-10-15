#include "tc_rt.h"

void fn_8c061b50(u32 param_r4)
{
    TcArgs args;
    u32 sp;
    u32 i;

    /* mov.l 0x8c061b58,r0 : r0 = 0x8c061b14 (kept for the callee) */
    /* bra 0x8c061698 with delay slot fmov.s fr12,@-r15 (runs before the branch) */
    sp = 0x8cffe000u - 4u;
    wrf32(sp, sh4_fr(12));

    args.r[0] = param_r4;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4u * i);
    }
    args.rlo[0] = 0x8c061b14u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;

    /* tail call: bra 0x8c061698 */
    (void)tc_call(0x8c061698u, &args);
}
