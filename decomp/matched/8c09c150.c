#include "tc_rt.h"

void fn_8c09c150(u32 param_r4)
{
    TcArgs args = {0};
    u32 sp = 0x8cffe000u;

    /* prologue: save r14..r8, fr15..fr12 and PR on the stack */
    wr32(sp - 4u, sh4_r(14));
    wr32(sp - 8u, sh4_r(13));
    wr32(sp - 12u, sh4_r(12));
    wr32(sp - 16u, sh4_r(11));
    wr32(sp - 20u, sh4_r(10));
    wr32(sp - 24u, sh4_r(9));
    wr32(sp - 28u, sh4_r(8));
    wrf32(sp - 32u, sh4_fr(15));
    wrf32(sp - 36u, sh4_fr(14));
    wrf32(sp - 40u, sh4_fr(13));
    wrf32(sp - 44u, sh4_fr(12));
    wr32(sp - 48u, 0u);

    /* jsr @r3 -> 0x8c09dcde with r4 unchanged */
    args.r[0] = param_r4;
    (void)tc_call(0x8c09dcdeu, &args);
}
