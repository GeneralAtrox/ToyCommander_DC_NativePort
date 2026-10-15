#include "tc_rt.h"

void fn_8c06167c(u32 param_r4)
{
    TcArgs args = {0};
    u32 r15 = 0x8cffe000u;
    u32 i;

    /* fmov.s fr12,@-r15 in the delay slot of bra: runs before the branch */
    r15 -= 4u;
    wrf32(r15, sh4_fr(12));

    /* mov.l 0x8c061684,r0: r0 = 0x8c061498, passed to the callee in r0 */
    args.r[0] = param_r4;
    args.rlo[0] = 0x8c061498u;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(r15 + 4u * i);
    }

    /* bra 0x8c061630: tail call, callee's r0 becomes our (void) return */
    (void)tc_call(0x8c061630u, &args);
    return;
}
