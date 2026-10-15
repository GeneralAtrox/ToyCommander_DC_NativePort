#include "game.h"

/* out = a * b. The matrix is multiplied on the FPU: b is loaded into XMTRX, a is
 * transformed through it, and the result is stored to out. fr12..fr15 are saved
 * around this and restored afterwards. */
void Mat3_Mul(Mat3 *out, const Mat3 *a, const Mat3 *b)
{
    f32 savedAccZ;
    f32 savedAccY;
    f32 savedAccX;
    f32 savedFr15;

    Xmtrx_LoadMat3(b);

    savedAccZ = sh4_fr(VACC_Z);
    savedAccY = sh4_fr(VACC_Y);
    savedAccX = sh4_fr(VACC_X);
    savedFr15 = sh4_fr(15);

    sh4_frchg();
    Xmtrx_LoadMat3(a);

    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_ftrv_fv(12);

    sh4_frchg();
    Xmtrx_StoreMat3(out);

    sh4_set_fr(15, savedFr15);
    sh4_set_fr(VACC_X, savedAccX);
    sh4_set_fr(VACC_Y, savedAccY);
    sh4_set_fr(VACC_Z, savedAccZ);
}
