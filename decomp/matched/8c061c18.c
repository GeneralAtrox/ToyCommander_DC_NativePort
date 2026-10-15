#include "tc_rt.h"

void fn_8c061c18(s32 param_r4)
{
    u32 addr = (u32)param_r4;

    /* fmov.s @r4+,fr4 / @r4+,fr5 / @r4,fr6 (SZ=0) */
    sh4_set_fr(4, rdf32(addr));
    sh4_set_fr(5, rdf32(addr + 4));
    sh4_set_fr(6, rdf32(addr + 8));

    /* fschg: SZ=1 */
    sh4_fschg();
    /* fmov fr13,fr0: fr0 = xf12, fr1 = xf13 */
    sh4_set_fr(0, sh4_xf(12));
    sh4_set_fr(1, sh4_xf(13));
    /* fmov fr15,fr2: fr2 = xf14, fr3 = xf15 */
    sh4_set_fr(2, sh4_xf(14));
    sh4_set_fr(3, sh4_xf(15));

    /* fschg: SZ=0 */
    sh4_fschg();
    /* fadd fr6,fr0 / fr5,fr1 / fr4,fr2 */
    sh4_set_fr(0, sh4_fr(0) + sh4_fr(6));
    sh4_set_fr(1, sh4_fr(1) + sh4_fr(5));
    sh4_set_fr(2, sh4_fr(2) + sh4_fr(4));

    /* fschg: SZ=1 */
    sh4_fschg();
    /* fmov fr0,fr13: xf12 = fr0, xf13 = fr1 */
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    /* fmov fr2,fr15: xf14 = fr2, xf15 = fr3 */
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));

    /* rts; delay slot fschg: SZ=0 */
    sh4_fschg();
}
