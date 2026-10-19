#include "tc_rt.h"

f32 fn_8c061c88(void)
{
    u32 r15 = 0x8cffe000u;
    f32 fr[16];
    int i;

    for (i = 0; i < 16; i++) {
        fr[i] = sh4_fr(i);
    }

    /* 8c061c88..8c061c8e: fmov.s fr12..fr15,@-r15 */
    r15 -= 4;
    wrf32(r15, fr[12]);
    r15 -= 4;
    wrf32(r15, fr[13]);
    r15 -= 4;
    wrf32(r15, fr[14]);
    r15 -= 4;
    wrf32(r15, fr[15]);

    /* 8c061c90: fschg (SZ=1, fmov moves pairs) */
    sh4_fschg();
    /* 8c061c92..8c061c9c: fmov fr1,fr0 ... fmov fr11,fr10 (pairs from xf) */
    fr[0] = sh4_xf(0);
    fr[1] = sh4_xf(1);
    fr[2] = sh4_xf(2);
    fr[3] = sh4_xf(3);
    fr[4] = sh4_xf(4);
    fr[5] = sh4_xf(5);
    fr[6] = sh4_xf(6);
    fr[7] = sh4_xf(7);
    fr[8] = sh4_xf(8);
    fr[9] = sh4_xf(9);
    fr[10] = sh4_xf(10);
    fr[11] = sh4_xf(11);
    /* 8c061c9e: fschg (SZ=0) */
    sh4_fschg();

    /* 8c061ca0..8c061cd0 (SZ=0) */
    fr[11] = fr[10];
    fr[11] = fr[11] * fr[5];
    fr[14] = fr[9];
    fr[14] = fr[14] * fr[4];
    fr[12] = fr[8];
    fr[12] = fr[12] * fr[5];
    fr[13] = fr[0];
    fr[11] = fr[11] * fr[0];
    fr[14] = fr[14] * fr[1];
    fr[12] = fr[12] * fr[2];
    fr[7] = fr[6];
    fr[7] = fr[7] * fr[9];
    fr[0] = fr[8];
    fr[0] = fr[0] * fr[6];
    fr[3] = fr[1];
    fr[3] = fr[3] * fr[4];
    fr[7] = fr[7] * fr[13];
    fr[0] = fr[0] * fr[1];
    fr[3] = fr[3] * fr[10];
    fr[11] = fr[11] + fr[14];
    fr[7] = fr[7] + fr[12];
    fr[0] = fr[0] - fr[3];

    /* 8c061ccc: fmov.s @r15+,fr15 */
    fr[15] = rdf32(r15);
    r15 += 4;
    /* 8c061cce */
    fr[11] = fr[11] - fr[7];
    /* 8c061cd0: fmov.s @r15+,fr14 */
    fr[14] = rdf32(r15);
    r15 += 4;
    /* 8c061cd2: fmov.s @r15+,fr13 */
    fr[13] = rdf32(r15);
    r15 += 4;
    /* 8c061cd4 */
    fr[0] = fr[0] + fr[11];
    /* 8c061cd6 rts, 8c061cd8 delay slot: fmov.s @r15+,fr12 */
    fr[12] = rdf32(r15);
    r15 += 4;

    for (i = 0; i < 16; i++) {
        sh4_set_fr(i, fr[i]);
    }

    return fr[0];
}
