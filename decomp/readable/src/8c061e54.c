#include "game.h"

/* Transposes the 3x3 corner of the 4x4 matrix held in fr0..fr11 (rows of four) and zeroes column 3. */
static void TransposeCorner3x3(void)
{
    f32 cells[3][3];
    int row;
    int col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            cells[row][col] = sh4_fr(row * 4 + col);
        }
    }
    for (col = 0; col < 3; col++) {
        for (row = 0; row < 3; row++) {
            sh4_set_fr(col * 4 + row, cells[row][col]);
        }
        sh4_set_fr(col * 4 + 3, 0.0f);
    }
}

/* Transposes the corner, then multiplies each of the three fr rows by XMTRX. */
static void TransposeAndTransformRows(void)
{
    int row;

    TransposeCorner3x3();
    for (row = 0; row < 12; row += 4) {
        sh4_ftrv_fv(row);
    }
}

/* Pops the matrix stack, then rotates the popped matrix's rows by the transpose-and-transform pass, twice. */
void Xmtrx_RotateByPopped(void)
{
    f32 savedTail[4];
    int i;

    /* fr12..fr15 of the caller's bank are kept across the bank switch. */
    for (i = 0; i < 4; i++) {
        savedTail[i] = sh4_fr(12 + i);
    }

    sh4_frchg();
    Xmtrx_Pop();

    TransposeAndTransformRows();
    TransposeAndTransformRows();

    sh4_frchg();
    for (i = 3; i >= 0; i--) {
        sh4_set_fr(12 + i, savedTail[i]);
    }
}
