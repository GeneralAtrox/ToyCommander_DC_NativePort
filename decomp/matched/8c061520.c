#include "tc_rt.h"

/* One fmov @rN+,DRn with FPSCR.SZ=1: the 8-byte transfer goes to the back-bank pair XDn.
 * The lower-addressed word goes to xf n, the higher-addressed word to xf n+1. */
static void fmov_xd_load(u32 addr, int n)
{
    sh4_set_xf(n, rdf32(addr));
    sh4_set_xf(n + 1, rdf32(addr + 4u));
}

void fn_8c061520(void)
{
    u32 r0;

    /* fschg twice (SZ toggled on and back off): no net FPSCR change, nothing to model. */
    r0 = rd32(0x8c0a84b0u);

    /* fmov.s @r0+ with SZ=1, fr15,fr13,...,fr1 -> XD14,XD12,...,XD0. Each post-increments r0 by 8. */
    fmov_xd_load(r0, 14);
    r0 += 8u;
    fmov_xd_load(r0, 12);
    r0 += 8u;
    fmov_xd_load(r0, 10);
    r0 += 8u;
    fmov_xd_load(r0, 8);
    r0 += 8u;
    fmov_xd_load(r0, 6);
    r0 += 8u;
    fmov_xd_load(r0, 4);
    r0 += 8u;
    fmov_xd_load(r0, 2);
    r0 += 8u;
    fmov_xd_load(r0, 0);
    r0 += 8u;

    /* rts with delay slot mov.l r0,@r1 */
    wr32(0x8c0a84b0u, r0);
}
