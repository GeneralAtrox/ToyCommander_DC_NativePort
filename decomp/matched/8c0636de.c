#include "tc_rt.h"

void fn_8c0636de(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0, 0, 0, 0, 0, 0, 0, 0}};
    f32 f0;
    f32 f3;

    /* sts.l PR,@-r15: the saved PR is not reachable through tc_rt.h, so it is not written here. */
    /* jsr @r3 -> 0x8c061208; fr12-fr14 are runtime state and are read back after the call. */
    f0 = tc_callf(0x8c061208u, &args);
    f0 = sh4_fsrra(f0);
    f3 = f0;
    sh4_set_fr(13, sh4_fr(13) * f3);
    sh4_set_fr(14, sh4_fr(14) * f3);
    /* fmov.s fr0,@r15 with r15 = 0x8cffdff8 */
    wrf32(0x8cffdff8u, f0);
    /* fmul fr3,fr12 in the rts delay slot */
    sh4_set_fr(12, sh4_fr(12) * f3);
}
