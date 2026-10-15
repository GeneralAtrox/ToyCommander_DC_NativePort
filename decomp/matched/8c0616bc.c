#include "tc_rt.h"

void fn_8c0616bc(u32 param_r4)
{
    TcArgs args = {0};
    u32 sp;
    u32 i;

    /* fmov.s fr12,@-r15 (delay slot of the bra below): r15 -= 4, store fr12 */
    sp = 0x8cffe000u - 4u;
    wrf32(sp, sh4_fr(12));

    /* mov.l 0x8c0616c4,r0: r0 = 0x8c0613cc. bra 0x8c061698: tail call with r4 unchanged */
    args.r[0] = param_r4;
    args.rlo[0] = 0x8c0613ccu;
    for (i = 0; i < 8; i++) {
        args.s[i] = rd32(sp + 4u * i);
    }
    (void)tc_call(0x8c061698u, &args);
}
