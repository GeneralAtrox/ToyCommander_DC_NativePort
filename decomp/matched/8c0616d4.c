#include "tc_rt.h"

void fn_8c0616d4(u32 param_r4)
{
    TcArgs args;
    f32 fr12;
    u32 r15;
    u32 i;

    /* mov.l 0x8c0616dc,r0 : r0 = 0x8c061498 (function 8c061498) */
    /* bra 0x8c061698 ; delay slot: fmov.s fr12,@-r15 (runs before the branch) */
    r15 = 0x8cffe000u;
    r15 = r15 - 4u;
    fr12 = sh4_fr(12);
    wrf32(r15, fr12);

    args.r[0] = param_r4;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    for (i = 0u; i < 8u; i++) {
        args.fr[i] = 0.0f;
    }
    for (i = 0u; i < 8u; i++) {
        args.s[i] = rd32(r15 + 4u * i);
    }
    args.rlo[0] = 0x8c061498u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;

    /* tail call: bra 0x8c061698 (void result, so the callee's r0 is dropped) */
    (void)tc_call(0x8c061698u, &args);
    return;
}
