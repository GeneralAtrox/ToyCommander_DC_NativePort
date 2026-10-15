#include "tc_rt.h"

void fn_8c061780(u32 param_r4)
{
    u32 r4 = param_r4;
    u32 r15 = 0x8cffe000u;

    /* fmov.s fr12,@-r15 ... fr15,@-r15 */
    r15 -= 4;
    wrf32(r15, sh4_fr(12));
    r15 -= 4;
    wrf32(r15, sh4_fr(13));
    r15 -= 4;
    wrf32(r15, sh4_fr(14));
    r15 -= 4;
    wrf32(r15, sh4_fr(15));

    /* fmov.s @r4+,frN (12 loads, r4 offsets 0..44) */
    sh4_set_fr(10, rdf32(r4 + 0));
    sh4_set_fr(6, rdf32(r4 + 4));
    sh4_set_fr(2, rdf32(r4 + 8));
    sh4_set_fr(9, rdf32(r4 + 12));
    sh4_set_fr(5, rdf32(r4 + 16));
    sh4_set_fr(1, rdf32(r4 + 20));
    sh4_set_fr(8, rdf32(r4 + 24));
    sh4_set_fr(4, rdf32(r4 + 28));
    sh4_set_fr(0, rdf32(r4 + 32));
    sh4_set_fr(11, rdf32(r4 + 36));
    sh4_set_fr(7, rdf32(r4 + 40));
    sh4_set_fr(3, rdf32(r4 + 44));

    sh4_fschg();
    /* fmov fr1,fr12 / fmov fr3,fr14 with SZ=1: odd N names xf(N-1), xfN */
    sh4_set_fr(12, sh4_xf(0));
    sh4_set_fr(13, sh4_xf(1));
    sh4_set_fr(14, sh4_xf(2));
    sh4_set_fr(15, sh4_xf(3));
    sh4_fschg();
    sh4_set_fr(0, sh4_fr(0) + sh4_fr(12));
    sh4_set_fr(1, sh4_fr(1) + sh4_fr(13));
    sh4_set_fr(2, sh4_fr(2) + sh4_fr(14));

    sh4_fschg();
    /* fmov fr5,fr12 / fmov fr7,fr14 with SZ=1 */
    sh4_set_fr(12, sh4_xf(4));
    sh4_set_fr(13, sh4_xf(5));
    sh4_set_fr(14, sh4_xf(6));
    sh4_set_fr(15, sh4_xf(7));
    sh4_fschg();
    sh4_set_fr(4, sh4_fr(4) + sh4_fr(12));
    sh4_set_fr(5, sh4_fr(5) + sh4_fr(13));
    sh4_set_fr(6, sh4_fr(6) + sh4_fr(14));

    sh4_fschg();
    /* fmov fr9,fr12 / fmov fr11,fr14 with SZ=1 */
    sh4_set_fr(12, sh4_xf(8));
    sh4_set_fr(13, sh4_xf(9));
    sh4_set_fr(14, sh4_xf(10));
    sh4_set_fr(15, sh4_xf(11));
    sh4_fschg();
    sh4_set_fr(8, sh4_fr(8) + sh4_fr(12));
    sh4_set_fr(9, sh4_fr(9) + sh4_fr(13));
    sh4_set_fr(10, sh4_fr(10) + sh4_fr(14));
    sh4_set_fr(11, sh4_fr(11) + sh4_fr(15));

    sh4_fschg();
    /* fmov fr13,fr12 / fmov fr15,fr14 with SZ=1 */
    sh4_set_fr(12, sh4_xf(12));
    sh4_set_fr(13, sh4_xf(13));
    sh4_set_fr(14, sh4_xf(14));
    sh4_set_fr(15, sh4_xf(15));
    sh4_fschg();
    sh4_set_fr(12, sh4_fr(12) + sh4_fr(3));
    sh4_set_fr(13, sh4_fr(13) + sh4_fr(7));
    sh4_set_fr(14, sh4_fr(14) + sh4_fr(11));

    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(15, 1.0f);

    sh4_frchg();
    /* fmov.s @r15+,fr15 / fr14 / fr13, then fr12 in the rts delay slot */
    sh4_set_fr(15, rdf32(r15));
    r15 += 4;
    sh4_set_fr(14, rdf32(r15));
    r15 += 4;
    sh4_set_fr(13, rdf32(r15));
    r15 += 4;
    sh4_set_fr(12, rdf32(r15));
}
