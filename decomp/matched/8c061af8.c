#include "tc_rt.h"

void fn_8c061af8(u32 param_r4)
{
    TcArgs args = {0};
    u32 sp;
    u32 i;

    /* fmov.s fr12,@-r15 (delay slot of the bra): r15 -= 4, then store fr12 at the new r15 */
    sp = 0x8cffe000u - 4u;
    wrf32(sp, sh4_fr(12));

    /* bra 0x8c061630: r4 is unchanged, r0 = 0x8c061ae0 from the mov.l literal */
    args.r[0] = param_r4;
    args.rlo[0] = 0x8c061ae0u;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    tc_call(0x8c061630u, &args);
}
