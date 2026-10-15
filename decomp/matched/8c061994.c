#include "tc_rt.h"

void fn_8c061994(void)
{
    u32 r0;

    /* 8c061994..8c06199e: push fr12..fr15 (FR=0, SZ=0) with fmov.s @-r15 */
    wrf32(0x8cffdffcu, sh4_fr(12));
    wrf32(0x8cffdff8u, sh4_fr(13));
    wrf32(0x8cffdff4u, sh4_fr(14));
    wrf32(0x8cffdff0u, sh4_fr(15));

    /* 8c061994, 8c0619a0..8c0619a8: r0 = *0x8c0a84b0, fschg, four pair loads (SZ=1) */
    r0 = rd32(0x8c0a84b0u);
    sh4_fschg();
    sh4_set_fr(6, rdf32(r0));
    sh4_set_fr(7, rdf32(r0 + 4u));
    r0 += 8u;
    sh4_set_fr(4, rdf32(r0));
    sh4_set_fr(5, rdf32(r0 + 4u));
    r0 += 8u;
    sh4_set_fr(2, rdf32(r0));
    sh4_set_fr(3, rdf32(r0 + 4u));
    r0 += 8u;
    sh4_set_fr(0, rdf32(r0));
    sh4_set_fr(1, rdf32(r0 + 4u));
    r0 += 8u;

    /* 8c0619aa..8c0619b0: fmov fr15,fr14 / fr13,fr12 / fr11,fr10 / fr9,fr8 (SZ=1, back-bank source) */
    sh4_set_fr(14, sh4_xf(14));
    sh4_set_fr(15, sh4_xf(15));
    sh4_set_fr(12, sh4_xf(12));
    sh4_set_fr(13, sh4_xf(13));
    sh4_set_fr(10, sh4_xf(10));
    sh4_set_fr(11, sh4_xf(11));
    sh4_set_fr(8, sh4_xf(8));
    sh4_set_fr(9, sh4_xf(9));

    /* 8c0619b2..8c0619c4: fschg (SZ=0), eight single subtractions */
    sh4_fschg();
    sh4_set_fr(8, sh4_fr(8) - sh4_fr(0));
    sh4_set_fr(9, sh4_fr(9) - sh4_fr(1));
    sh4_set_fr(10, sh4_fr(10) - sh4_fr(2));
    sh4_set_fr(11, sh4_fr(11) - sh4_fr(3));
    sh4_set_fr(12, sh4_fr(12) - sh4_fr(4));
    sh4_set_fr(13, sh4_fr(13) - sh4_fr(5));
    sh4_set_fr(14, sh4_fr(14) - sh4_fr(6));
    sh4_set_fr(15, sh4_fr(15) - sh4_fr(7));

    /* 8c0619c4..8c0619d0: fschg (SZ=1), frchg (FR=1), four pair loads from r0 */
    sh4_fschg();
    sh4_frchg();
    sh4_set_fr(14, rdf32(r0));
    sh4_set_fr(15, rdf32(r0 + 4u));
    r0 += 8u;
    sh4_set_fr(12, rdf32(r0));
    sh4_set_fr(13, rdf32(r0 + 4u));
    r0 += 8u;
    sh4_set_fr(10, rdf32(r0));
    sh4_set_fr(11, rdf32(r0 + 4u));
    r0 += 8u;
    sh4_set_fr(8, rdf32(r0));
    sh4_set_fr(9, rdf32(r0 + 4u));
    r0 += 8u;

    /* 8c0619d0..8c0619ea: fschg (SZ=0), subtractions interleaved with the pops and the store to 0x8c0a84b0 */
    sh4_fschg();
    sh4_set_fr(7, sh4_fr(7) - sh4_fr(15));
    wr32(0x8c0a84b0u, r0);
    sh4_set_fr(6, sh4_fr(6) - sh4_fr(14));
    sh4_set_fr(15, rdf32(0x8cffdff0u));
    sh4_set_fr(5, sh4_fr(5) - sh4_fr(13));
    sh4_set_fr(4, sh4_fr(4) - sh4_fr(12));
    sh4_set_fr(14, rdf32(0x8cffdff4u));
    sh4_set_fr(3, sh4_fr(3) - sh4_fr(11));
    sh4_set_fr(2, sh4_fr(2) - sh4_fr(10));
    sh4_set_fr(13, rdf32(0x8cffdff8u));
    sh4_set_fr(1, sh4_fr(1) - sh4_fr(9));
    sh4_set_fr(0, sh4_fr(0) - sh4_fr(8));
    sh4_set_fr(12, rdf32(0x8cffdffcu));

    /* 8c0619ec..8c0619f8: fschg (SZ=1), four pair moves into the back bank, rts, delay-slot fschg (SZ=0) */
    sh4_fschg();
    sh4_set_xf(6, sh4_fr(6));
    sh4_set_xf(7, sh4_fr(7));
    sh4_set_xf(4, sh4_fr(4));
    sh4_set_xf(5, sh4_fr(5));
    sh4_set_xf(2, sh4_fr(2));
    sh4_set_xf(3, sh4_fr(3));
    sh4_set_xf(0, sh4_fr(0));
    sh4_set_xf(1, sh4_fr(1));
    sh4_fschg();
}
