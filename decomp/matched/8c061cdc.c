#include "tc_rt.h"

void fn_8c061cdc(void)
{
    f32 fr[16];
    f32 xf[16];
    u32 r15;
    u32 n;

    /* 8c061cdc-8c061cea: fmov.s fr12..fr15,@-r15 (SZ=0, FR=0: entry values) */
    r15 = 0x8cffe000u;
    r15 -= 4u;
    wrf32(r15, sh4_fr(12));
    r15 -= 4u;
    wrf32(r15, sh4_fr(13));
    r15 -= 4u;
    wrf32(r15, sh4_fr(14));
    r15 -= 4u;
    wrf32(r15, sh4_fr(15));

    /* 8c061ce4: frchg */
    sh4_frchg();
    for (n = 0; n < 16; n++) {
        fr[n] = sh4_fr((int)n);
        xf[n] = sh4_xf((int)n);
    }

    /* 8c061ce6-8c061d00: SZ=0 */
    fr[12] = fr[10];
    fr[12] = fr[12] * fr[5];
    fr[7] = fr[6];
    fr[7] = fr[7] * fr[9];
    fr[13] = fr[2];
    fr[13] = fr[13] * fr[9];
    fr[3] = fr[10];
    fr[3] = fr[3] * fr[1];
    fr[12] = fr[12] - fr[7];
    fr[14] = fr[6];
    fr[14] = fr[14] * fr[1];
    fr[7] = fr[5];
    fr[7] = fr[7] * fr[2];
    fr[15] = 0.0f;
    fr[13] = fr[13] - fr[3];
    fr[14] = fr[14] - fr[7];

    /* 8c061d06-8c061d0c: fschg; fmov fr12,fr1; fmov fr14,fr3; fschg */
    sh4_fschg();
    xf[0] = fr[12];
    xf[1] = fr[13];
    xf[2] = fr[14];
    xf[3] = fr[15];
    sh4_fschg();

    /* 8c061d0e-8c061d2a: SZ=0 */
    fr[12] = fr[6];
    fr[12] = fr[12] * fr[8];
    fr[7] = fr[10];
    fr[7] = fr[7] * fr[4];
    fr[13] = fr[10];
    fr[13] = fr[13] * fr[0];
    fr[3] = fr[8];
    fr[3] = fr[3] * fr[2];
    fr[12] = fr[12] - fr[7];
    fr[14] = fr[2];
    fr[14] = fr[14] * fr[4];
    fr[7] = fr[6];
    fr[7] = fr[7] * fr[0];
    fr[13] = fr[13] - fr[3];
    fr[14] = fr[14] - fr[7];

    /* 8c061d2c-8c061d32: fschg; fmov fr12,fr5; fmov fr14,fr7; fschg */
    sh4_fschg();
    xf[4] = fr[12];
    xf[5] = fr[13];
    xf[6] = fr[14];
    xf[7] = fr[15];
    sh4_fschg();

    /* 8c061d34-8c061d50: SZ=0 */
    fr[12] = fr[9];
    fr[12] = fr[12] * fr[0];
    fr[7] = fr[1];
    fr[7] = fr[7] * fr[4];
    fr[13] = fr[1];
    fr[13] = fr[13] * fr[8];
    fr[3] = fr[9];
    fr[3] = fr[3] * fr[0];
    fr[12] = fr[12] - fr[7];
    fr[14] = fr[5];
    fr[14] = fr[14] * fr[0];
    fr[7] = fr[1];
    fr[7] = fr[7] * fr[4];
    fr[13] = fr[13] - fr[3];
    fr[14] = fr[14] - fr[7];

    /* 8c061d52-8c061d58: fschg; fmov fr12,fr9; fmov fr14,fr11; fschg */
    sh4_fschg();
    xf[8] = fr[12];
    xf[9] = fr[13];
    xf[10] = fr[14];
    xf[11] = fr[15];
    sh4_fschg();

    /* 8c061d5a-8c061d5e: fldi0 fr12, fr13, fr14 (SZ=0) */
    fr[12] = 0.0f;
    fr[13] = 0.0f;
    fr[14] = 0.0f;

    /* 8c061d60-8c061d66: fschg; fmov fr12,fr13; fmov fr14,fr15; fschg */
    sh4_fschg();
    xf[12] = fr[12];
    xf[13] = fr[13];
    xf[14] = fr[14];
    xf[15] = fr[15];
    sh4_fschg();

    /* 8c061d68-8c061d70: fmov.s @r15+,fr15 / fr14 / fr13 / (rts) fr12 */
    fr[15] = rdf32(r15);
    r15 += 4u;
    fr[14] = rdf32(r15);
    r15 += 4u;
    fr[13] = rdf32(r15);
    r15 += 4u;
    fr[12] = rdf32(r15);
    r15 += 4u;

    for (n = 0; n < 16; n++) {
        sh4_set_fr((int)n, fr[n]);
        sh4_set_xf((int)n, xf[n]);
    }
}
