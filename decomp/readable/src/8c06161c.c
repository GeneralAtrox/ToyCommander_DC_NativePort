#include "game.h"

/* The loader returns the routine that applies the loaded matrix to a vector. */
typedef void (*Mat3ApplyFn)(const Mat3 *m);
typedef Mat3ApplyFn (*Mat3LoadFn)(const Mat3 *m);

/* out = a * b. The matrix is multiplied on the FPU: b is loaded into XMTRX, a is
 * transformed through it, and the result is stored to out. fr12..fr15 are saved
 * around this and restored afterwards. */
void Mat3_Mul(Mat3 *out, const Mat3 *a, const Mat3 *b)
{
    Mat3LoadFn loadMat3;
    Mat3ApplyFn applyMat3;
    f32 savedAccZ;
    f32 savedAccY;
    f32 savedAccX;
    f32 savedFr15;

    loadMat3 = (Mat3LoadFn)Xmtrx_LoadMat3;
    applyMat3 = loadMat3(b);

    savedAccZ = sh4_fr(VACC_Z);
    savedAccY = sh4_fr(VACC_Y);
    savedAccX = sh4_fr(VACC_X);
    savedFr15 = sh4_fr(15);

    sh4_frchg();
    applyMat3(a);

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
