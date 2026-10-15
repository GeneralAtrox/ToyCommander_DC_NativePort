#include "tc_rt.h"

void fn_8c0616c8(u32 param_r4)
{
    u32 r15;
    TcArgs args;
    u32 k;

    /* delay slot of bra: fmov.s fr12,@-r15 */
    r15 = 0x8cffe000u - 4u;
    wrf32(r15, sh4_fr(12));

    /* bra 0x8c061698 (tail call), r0 = 0x8c0613f4 */
    args.r[0] = param_r4;
    args.r[1] = 0u;
    args.r[2] = 0u;
    args.r[3] = 0u;
    for (k = 0u; k < 8u; k++) {
        args.fr[k] = 0.0f;
        args.s[k] = rd32(r15 + 4u * k);
    }
    args.rlo[0] = 0x8c0613f4u;
    args.rlo[1] = 0u;
    args.rlo[2] = 0u;
    args.rlo[3] = 0u;
    (void)tc_call(0x8c061698u, &args);
}
