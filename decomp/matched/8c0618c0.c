#include "tc_rt.h"

void fn_8c0618c0(u32 param_r4)
{
    u32 sp = 0x8cffe000u;

    /* fmov.s fr12..fr15,@-r15 */
    wrf32(sp - 4u, sh4_fr(12));
    wrf32(sp - 8u, sh4_fr(13));
    wrf32(sp - 12u, sh4_fr(14));
    wrf32(sp - 16u, sh4_fr(15));

    /* fmov.s @r4+ loads, in asm order: fr10 fr6 fr2 fr9 fr5 fr1 fr8 fr4 fr0 fr11 fr7, then @r4 -> fr3 */
    sh4_set_fr(10, rdf32(param_r4 + 0u));
    sh4_set_fr(6, rdf32(param_r4 + 4u));
    sh4_set_fr(2, rdf32(param_r4 + 8u));
    sh4_set_fr(9, rdf32(param_r4 + 12u));
    sh4_set_fr(5, rdf32(param_r4 + 16u));
    sh4_set_fr(1, rdf32(param_r4 + 20u));
    sh4_set_fr(8, rdf32(param_r4 + 24u));
    sh4_set_fr(4, rdf32(param_r4 + 28u));
    sh4_set_fr(0, rdf32(param_r4 + 32u));
    sh4_set_fr(11, rdf32(param_r4 + 36u));
    sh4_set_fr(7, rdf32(param_r4 + 40u));
    sh4_set_fr(3, rdf32(param_r4 + 44u));

    /* fschg; fmov fr1,fr12; fmov fr3,fr14; fschg (pairs: xf0,xf1 -> fr12,fr13; xf2,xf3 -> fr14,fr15) */
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(0));
    sh4_set_fr(13, sh4_xf(1));
    sh4_set_fr(14, sh4_xf(2));
    sh4_set_fr(15, sh4_xf(3));
    sh4_fschg();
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
    sh4_set_fr(12, sh4_fr(12) - sh4_fr(3));
    sh4_set_fr(13, sh4_fr(13) - sh4_fr(7));
    sh4_set_fr(14, sh4_fr(14) - sh4_fr(11));

    /* fldi0 fr11; fldi0 fr7; fldi0 fr3; fldi1 fr15 */
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(15, 1.0f);

    /* frchg */
    sh4_frchg();

    /* fmov.s @r15+,fr15; fmov.s @r15+,fr14; fmov.s @r15+,fr13; rts; fmov.s @r15+,fr12 (delay slot) */
    sh4_set_fr(15, rdf32(sp - 16u));
    sh4_set_fr(14, rdf32(sp - 12u));
    sh4_set_fr(13, rdf32(sp - 8u));
    sh4_set_fr(12, rdf32(sp - 4u));
}
