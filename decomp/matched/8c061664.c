#include "tc_rt.h"

void fn_8c061664(u32 param_r4)
{
    TcArgs args = { { param_r4 }, { 0.0f }, { 0u }, { 0x8c0613ccu } };
    u32 r15;

    /* delay slot of bra: fmov.s fr12,@-r15 (r15 -= 4, store fr12) */
    r15 = 0x8cffe000u - 4u;
    wrf32(r15, sh4_fr(12));

    /* mov.l 0x8c06166c,r0 (r0 = 0x8c0613cc); bra 0x8c061630: tail call, r4 unchanged */
    (void)tc_call(0x8c061630u, &args);
}
