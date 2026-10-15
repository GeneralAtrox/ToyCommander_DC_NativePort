#include "game.h"

/* Moves the 3x3 held row by row in fr0..fr11 (stride 4) into column vectors: column j goes to
 * fr[4j..4j+2] with fr[4j+3] = 0, ready for sh4_ftrv_fv. */
static void Fr_GatherColumns(void)
{
    f32 src[12];
    int row;
    int col;

    for (row = 0; row < 12; row++) {
        src[row] = sh4_fr(row);
    }
    for (col = 0; col < 3; col++) {
        for (row = 0; row < 3; row++) {
            sh4_set_fr(4 * col + row, src[4 * row + col]);
        }
        sh4_set_fr(4 * col + 3, 0.0f);
    }
}

/* Multiplies each column vector in fr0..fr11 by XMTRX. */
static void Fr_TransformColumns(void)
{
    int n;

    for (n = 0; n < 12; n += 4) {
        sh4_ftrv_fv(n);
    }
}

/* Rotates the 3x3 held in fr0..fr11 by the matrix m (XMTRX = m): the result is M * A * M^T.
 * The vector accumulator (fr12..fr14) and fr15 are kept across the call. */
void Xmtrx_RotateMat3(const Mat3 *m)
{
    f32 saved_acc_z;
    f32 saved_acc_y;
    f32 saved_acc_x;
    f32 saved_extra;

    saved_acc_z = sh4_fr(VACC_Z);
    saved_acc_y = sh4_fr(VACC_Y);
    saved_acc_x = sh4_fr(VACC_X);
    sh4_frchg();
    saved_extra = sh4_fr(15);

    Xmtrx_LoadMat3(m);

    sh4_frchg();
    Fr_GatherColumns();
    Fr_TransformColumns();
    Fr_GatherColumns();
    Fr_TransformColumns();
    sh4_frchg();

    /* Restored into the bank selected after the final frchg, as the original does. */
    sh4_set_fr(15, saved_extra);
    sh4_set_fr(VACC_X, saved_acc_x);
    sh4_set_fr(VACC_Y, saved_acc_y);
    sh4_set_fr(VACC_Z, saved_acc_z);
}
