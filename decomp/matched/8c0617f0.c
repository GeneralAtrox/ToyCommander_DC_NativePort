#include "tc_rt.h"

void fn_8c0617f0(u32 param_r4)
{
    u32 r4 = param_r4;
    u32 r15 = 0x8cffe000u;

    /* fmov.s fr12,@-r15 ... fmov.s fr15,@-r15 */
    r15 -= 4u;
    wrf32(r15, sh4_fr(12));
    r15 -= 4u;
    wrf32(r15, sh4_fr(13));
    r15 -= 4u;
    wrf32(r15, sh4_fr(14));
    r15 -= 4u;
    wrf32(r15, sh4_fr(15));

    /* fmov.s @r4+,frN (SZ=0) */
    sh4_set_fr(10, rdf32(r4));
    r4 += 4u;
    sh4_set_fr(6, rdf32(r4));
    r4 += 4u;
    sh4_set_fr(2, rdf32(r4));
    r4 += 4u;
    sh4_set_fr(9, rdf32(r4));
    r4 += 4u;
    sh4_set_fr(5, rdf32(r4));
    r4 += 4u;
    sh4_set_fr(1, rdf32(r4));
    r4 += 4u;
    sh4_set_fr(8, rdf32(r4));
    r4 += 4u;
    sh4_set_fr(4, rdf32(r4));
    r4 += 4u;
    sh4_set_fr(0, rdf32(r4));

    /* fschg: SZ=1, fmov moves pairs (odd N = xf(N-1), xfN) */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(0));
    sh4_set_fr(13, sh4_xf(1));
    sh4_set_fr(14, sh4_xf(2));
    sh4_set_fr(15, sh4_xf(3));

    /* fschg: SZ=0 */
    sh4_fschg();
    sh4_set_fr(0, sh4_fr(0) + sh4_fr(12));
    sh4_set_fr(1, sh4_fr(1) + sh4_fr(13));
    sh4_set_fr(2, sh4_fr(2) + sh4_fr(14));

    /* fschg: SZ=1 */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(4));
    sh4_set_fr(13, sh4_xf(5));
    sh4_set_fr(14, sh4_xf(6));
    sh4_set_fr(15, sh4_xf(7));

    /* fschg: SZ=0 */
    sh4_fschg();
    sh4_set_fr(4, sh4_fr(4) + sh4_fr(12));
    sh4_set_fr(5, sh4_fr(5) + sh4_fr(13));
    sh4_set_fr(6, sh4_fr(6) + sh4_fr(14));

    /* fschg: SZ=1 */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(8));
    sh4_set_fr(13, sh4_xf(9));
    sh4_set_fr(14, sh4_xf(10));
    sh4_set_fr(15, sh4_xf(11));

    /* fschg: SZ=0 */
    sh4_fschg();
    sh4_set_fr(8, sh4_fr(8) + sh4_fr(12));
    sh4_set_fr(9, sh4_fr(9) + sh4_fr(13));
    sh4_set_fr(10, sh4_fr(10) + sh4_fr(14));
    sh4_set_fr(11, sh4_fr(11) + sh4_fr(15));

    /* fschg: SZ=1 */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(12));
    sh4_set_fr(13, sh4_xf(13));
    sh4_set_fr(14, sh4_xf(14));
    sh4_set_fr(15, sh4_xf(15));

    /* fschg: SZ=0 */
    sh4_fschg();

    /* fldi0 fr11; fldi0 fr7; fldi0 fr3; fldi1 fr15 */
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(15, 1.0f);

    /* frchg */
    sh4_frchg();

    /* fmov.s @r15+,fr15; fmov.s @r15+,fr14; fmov.s @r15+,fr13;
     * rts; delay slot: fmov.s @r15+,fr12 */
    sh4_set_fr(15, rdf32(r15));
    r15 += 4u;
    sh4_set_fr(14, rdf32(r15));
    r15 += 4u;
    sh4_set_fr(13, rdf32(r15));
    r15 += 4u;
    sh4_set_fr(12, rdf32(r15));
    r15 += 4u;
}
