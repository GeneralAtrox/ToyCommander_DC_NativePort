#include "tc_rt.h"

void fn_8c061930(u32 param_r4)
{
    u32 r4 = param_r4;

    /* fmov.s fr12..fr15,@-r15: save the callee-owned registers below r15 */
    wrf32(0x8cffdffc, sh4_fr(12));
    wrf32(0x8cffdff8, sh4_fr(13));
    wrf32(0x8cffdff4, sh4_fr(14));
    wrf32(0x8cffdff0, sh4_fr(15));

    /* fmov.s @r4+,frN: nine single-precision loads */
    sh4_set_fr(10, rdf32(r4));
    r4 += 4;
    sh4_set_fr(6, rdf32(r4));
    r4 += 4;
    sh4_set_fr(2, rdf32(r4));
    r4 += 4;
    sh4_set_fr(9, rdf32(r4));
    r4 += 4;
    sh4_set_fr(5, rdf32(r4));
    r4 += 4;
    sh4_set_fr(1, rdf32(r4));
    r4 += 4;
    sh4_set_fr(8, rdf32(r4));
    r4 += 4;
    sh4_set_fr(4, rdf32(r4));
    r4 += 4;
    sh4_set_fr(0, rdf32(r4));

    /* fschg; fmov fr1,fr12; fmov fr3,fr14; fschg
     * With SZ=1 an odd source names xf(N-1), xfN and an even destination names frN, frN+1 */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(0));
    sh4_set_fr(13, sh4_xf(1));
    sh4_set_fr(14, sh4_xf(2));
    sh4_set_fr(15, sh4_xf(3));
    sh4_fschg();

    /* fsub fr12,fr0; fsub fr13,fr1; fsub fr14,fr2 */
    sh4_set_fr(0, sh4_fr(0) - sh4_fr(12));
    sh4_set_fr(1, sh4_fr(1) - sh4_fr(13));
    sh4_set_fr(2, sh4_fr(2) - sh4_fr(14));

    /* fschg; fmov fr5,fr12; fmov fr7,fr14; fschg */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(4));
    sh4_set_fr(13, sh4_xf(5));
    sh4_set_fr(14, sh4_xf(6));
    sh4_set_fr(15, sh4_xf(7));
    sh4_fschg();

    /* fsub fr12,fr4; fsub fr13,fr5; fsub fr14,fr6 */
    sh4_set_fr(4, sh4_fr(4) - sh4_fr(12));
    sh4_set_fr(5, sh4_fr(5) - sh4_fr(13));
    sh4_set_fr(6, sh4_fr(6) - sh4_fr(14));

    /* fschg; fmov fr9,fr12; fmov fr11,fr14; fschg */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(8));
    sh4_set_fr(13, sh4_xf(9));
    sh4_set_fr(14, sh4_xf(10));
    sh4_set_fr(15, sh4_xf(11));
    sh4_fschg();

    /* fsub fr12,fr8; fsub fr13,fr9; fsub fr14,fr10; fsub fr15,fr11 */
    sh4_set_fr(8, sh4_fr(8) - sh4_fr(12));
    sh4_set_fr(9, sh4_fr(9) - sh4_fr(13));
    sh4_set_fr(10, sh4_fr(10) - sh4_fr(14));
    sh4_set_fr(11, sh4_fr(11) - sh4_fr(15));

    /* fschg; fmov fr13,fr12; fmov fr15,fr14; fschg */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(12));
    sh4_set_fr(13, sh4_xf(13));
    sh4_set_fr(14, sh4_xf(14));
    sh4_set_fr(15, sh4_xf(15));
    sh4_fschg();

    /* fldi0 fr11; fldi0 fr7; fldi0 fr3; fldi1 fr15 */
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(15, 1.0f);

    /* frchg; then restore fr15..fr12 from the stack (r15 walks up to 0x8cffe000) */
    sh4_frchg();
    sh4_set_fr(15, rdf32(0x8cffdff0));
    sh4_set_fr(14, rdf32(0x8cffdff4));
    sh4_set_fr(13, rdf32(0x8cffdff8));
    sh4_set_fr(12, rdf32(0x8cffdffc));
}
