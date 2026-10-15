#include "tc_rt.h"

void fn_8c061854(void)
{
    u32 r0;
    u32 r15 = 0x8cffe000u;

    /* 8c061856..8c06185e: push fr12, fr13, (load r0), fr14, fr15 */
    r15 -= 4;
    wrf32(r15, sh4_fr(12));
    r15 -= 4;
    wrf32(r15, sh4_fr(13));
    r0 = rd32(0x8c0a84b0u);
    r15 -= 4;
    wrf32(r15, sh4_fr(14));
    r15 -= 4;
    wrf32(r15, sh4_fr(15));

    /* 8c061860: fschg (SZ=1, fmov.s moves pairs) */
    sh4_fschg();
    /* 8c061862..8c061868: fmov.s @r0+ pairs into fr14, fr12, fr10, fr8 */
    sh4_set_fr(14, rdf32(r0));
    sh4_set_fr(15, rdf32(r0 + 4));
    r0 += 8;
    sh4_set_fr(12, rdf32(r0));
    sh4_set_fr(13, rdf32(r0 + 4));
    r0 += 8;
    sh4_set_fr(10, rdf32(r0));
    sh4_set_fr(11, rdf32(r0 + 4));
    r0 += 8;
    sh4_set_fr(8, rdf32(r0));
    sh4_set_fr(9, rdf32(r0 + 4));
    r0 += 8;
    /* 8c06186a..8c061870: fmov fr15,fr6 / fr13,fr4 / fr11,fr2 / fr9,fr0 (odd source = xf pair) */
    sh4_set_fr(6, sh4_xf(14));
    sh4_set_fr(7, sh4_xf(15));
    sh4_set_fr(4, sh4_xf(12));
    sh4_set_fr(5, sh4_xf(13));
    sh4_set_fr(2, sh4_xf(10));
    sh4_set_fr(3, sh4_xf(11));
    sh4_set_fr(0, sh4_xf(8));
    sh4_set_fr(1, sh4_xf(9));

    /* 8c061872: fschg (SZ=0) */
    sh4_fschg();
    /* 8c061874..8c061882: fsub fr0..fr7 from fr8..fr15 (single) */
    sh4_set_fr(8, sh4_fr(8) - sh4_fr(0));
    sh4_set_fr(9, sh4_fr(9) - sh4_fr(1));
    sh4_set_fr(10, sh4_fr(10) - sh4_fr(2));
    sh4_set_fr(11, sh4_fr(11) - sh4_fr(3));
    sh4_set_fr(12, sh4_fr(12) - sh4_fr(4));
    sh4_set_fr(13, sh4_fr(13) - sh4_fr(5));
    sh4_set_fr(14, sh4_fr(14) - sh4_fr(6));
    sh4_set_fr(15, sh4_fr(15) - sh4_fr(7));

    /* 8c061884: fschg (SZ=1), 8c061886: frchg (FR=1) */
    sh4_fschg();
    sh4_frchg();
    /* 8c061888..8c06188e: fmov.s @r0+ pairs into fr14, fr12, fr10, fr8 (new bank) */
    sh4_set_fr(14, rdf32(r0));
    sh4_set_fr(15, rdf32(r0 + 4));
    r0 += 8;
    sh4_set_fr(12, rdf32(r0));
    sh4_set_fr(13, rdf32(r0 + 4));
    r0 += 8;
    sh4_set_fr(10, rdf32(r0));
    sh4_set_fr(11, rdf32(r0 + 4));
    r0 += 8;
    sh4_set_fr(8, rdf32(r0));
    sh4_set_fr(9, rdf32(r0 + 4));
    r0 += 8;

    /* 8c061890: fschg (SZ=0) */
    sh4_fschg();
    /* 8c061892: fsub fr7,fr15 */
    sh4_set_fr(15, sh4_fr(15) - sh4_fr(7));
    /* 8c061894: mov.l r0,@r1 */
    wr32(0x8c0a84b0u, r0);
    /* 8c061896: fsub fr6,fr14 */
    sh4_set_fr(14, sh4_fr(14) - sh4_fr(6));
    /* 8c061898: fmov.s @r15+,fr15 */
    sh4_set_fr(15, rdf32(r15));
    r15 += 4;
    /* 8c06189a, 8c06189c: fsub fr5,fr13 / fr4,fr12 */
    sh4_set_fr(13, sh4_fr(13) - sh4_fr(5));
    sh4_set_fr(12, sh4_fr(12) - sh4_fr(4));
    /* 8c06189e: fmov.s @r15+,fr14 */
    sh4_set_fr(14, rdf32(r15));
    r15 += 4;
    /* 8c0618a0, 8c0618a2: fsub fr3,fr11 / fr2,fr10 */
    sh4_set_fr(11, sh4_fr(11) - sh4_fr(3));
    sh4_set_fr(10, sh4_fr(10) - sh4_fr(2));
    /* 8c0618a4: fmov.s @r15+,fr13 */
    sh4_set_fr(13, rdf32(r15));
    r15 += 4;
    /* 8c0618a6, 8c0618a8: fsub fr1,fr9 / fr0,fr8 */
    sh4_set_fr(9, sh4_fr(9) - sh4_fr(1));
    sh4_set_fr(8, sh4_fr(8) - sh4_fr(0));
    /* 8c0618aa: fmov.s @r15+,fr12 */
    sh4_set_fr(12, rdf32(r15));
    r15 += 4;

    /* 8c0618ac: fschg (SZ=1) */
    sh4_fschg();
    /* 8c0618ae..8c0618b4: fmov fr14,fr7 / fr12,fr5 / fr10,fr3 / fr8,fr1 (odd dest = xf pair) */
    sh4_set_xf(6, sh4_fr(14));
    sh4_set_xf(7, sh4_fr(15));
    sh4_set_xf(4, sh4_fr(12));
    sh4_set_xf(5, sh4_fr(13));
    sh4_set_xf(2, sh4_fr(10));
    sh4_set_xf(3, sh4_fr(11));
    sh4_set_xf(0, sh4_fr(8));
    sh4_set_xf(1, sh4_fr(9));

    /* 8c0618b6: rts, 8c0618b8: delay slot fschg (SZ=0) */
    sh4_fschg();
}
