#include "game.h"

/* Cross products of the 3x3 part of the rotation in the FPU bank (rows 0..2 of a 3x4 matrix, stride 4):
 * xf0..xf11 get the adjugate-style products, the fourth column of each row is 0. */
void Xmtrx_Adjugate(void)
{
    f32 frBank[16];
    f32 xfBank[16];
    f32 savedFr[4];
    f32 m00;
    f32 m01;
    f32 m02;
    f32 m10;
    f32 m11;
    f32 m12;
    f32 m20;
    f32 m21;
    f32 m22;
    u32 n;

    for (n = 0; n < 4; n++) {
        savedFr[n] = sh4_fr((int)(12 + n));
    }

    sh4_frchg();
    for (n = 0; n < 16; n++) {
        frBank[n] = sh4_fr((int)n);
        xfBank[n] = sh4_xf((int)n);
    }

    m00 = frBank[0];
    m01 = frBank[1];
    m02 = frBank[2];
    m10 = frBank[4];
    m11 = frBank[5];
    m12 = frBank[6];
    m20 = frBank[8];
    m21 = frBank[9];
    m22 = frBank[10];

    sh4_fschg();
    xfBank[0] = m11 * m22 - m12 * m21;
    xfBank[1] = m02 * m21 - m22 * m01;
    xfBank[2] = m12 * m01 - m11 * m02;
    xfBank[3] = 0.0f;
    sh4_fschg();

    sh4_fschg();
    xfBank[4] = m12 * m20 - m22 * m10;
    xfBank[5] = m22 * m00 - m20 * m02;
    xfBank[6] = m02 * m10 - m12 * m00;
    xfBank[7] = 0.0f;
    sh4_fschg();

    sh4_fschg();
    xfBank[8] = m21 * m00 - m01 * m10;
    xfBank[9] = m01 * m20 - m21 * m00;
    xfBank[10] = m11 * m00 - m01 * m10;
    xfBank[11] = 0.0f;
    sh4_fschg();

    sh4_fschg();
    xfBank[12] = 0.0f;
    xfBank[13] = 0.0f;
    xfBank[14] = 0.0f;
    xfBank[15] = 0.0f;
    sh4_fschg();

    /* The last products stay in the fr bank as scratch values; fr12..fr15 get their entry values back. */
    frBank[3] = m21 * m00;
    frBank[7] = m01 * m10;
    frBank[12] = savedFr[0];
    frBank[13] = savedFr[1];
    frBank[14] = savedFr[2];
    frBank[15] = savedFr[3];

    for (n = 0; n < 16; n++) {
        sh4_set_fr((int)n, frBank[n]);
        sh4_set_xf((int)n, xfBank[n]);
    }
}
