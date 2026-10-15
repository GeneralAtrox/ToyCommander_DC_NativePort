#include "tc_rt.h"

void fn_8c0616e0(u32 param_r4)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u - 4u;
    u32 i;

    /* fmov.s fr12,@-r15 (delay slot of bra): r15 -= 4, then store fr12 at the new r15 */
    wrf32(sp, sh4_fr(12));

    /* mov.l 0x8c0616e8,r0 gives r0 = 0x8c0614c0; the bra then tail-calls 0x8c061698 */
    args.r[0] = param_r4;
    args.rlo[0] = 0x8c0614c0u;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    (void)tc_call(0x8c061698u, &args);
}
