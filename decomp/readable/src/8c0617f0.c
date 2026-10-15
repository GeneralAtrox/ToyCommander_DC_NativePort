#include "game.h"

/* Returns component 0, 1 or 2 of v (x, y or z). */
static f32 Vec3_Component(const Vec3 *v, int component)
{
    if (component == 0) {
        return v->x;
    }
    if (component == 1) {
        return v->y;
    }
    return v->z;
}

/* Adds the 3x3 block of m to the top-left 3x3 of XMTRX (xf0..xf15) and sets the bottom row to 0 0 0 1.
 * The translation column (xf12..xf14) is kept. The sums are built in the front bank and frchg swaps them
 * into XMTRX. XMTRX element (row r, column c) gets Mat3 row 2 - r, component 2 - c. */
void Xmtrx_AddMat3(const Mat3 *m)
{
    f32 caller_fr[4];
    int i;
    int xmtrx_row;
    int xmtrx_col;
    int index;

    for (i = 0; i < 4; i++) {
        caller_fr[i] = sh4_fr(12 + i);
    }

    for (xmtrx_col = 0; xmtrx_col < 3; xmtrx_col++) {
        for (xmtrx_row = 0; xmtrx_row < 3; xmtrx_row++) {
            index = 4 * xmtrx_col + xmtrx_row;
            sh4_set_fr(index, Vec3_Component(&m->row[2 - xmtrx_row], 2 - xmtrx_col) + sh4_xf(index));
        }
    }

    for (xmtrx_col = 0; xmtrx_col < 3; xmtrx_col++) {
        sh4_set_fr(4 * xmtrx_col + 3, 0.0f);
    }
    for (i = 12; i < 15; i++) {
        sh4_set_fr(i, sh4_xf(i));
    }
    sh4_set_fr(15, 1.0f);

    sh4_frchg();

    for (i = 0; i < 4; i++) {
        sh4_set_fr(12 + i, caller_fr[i]);
    }
}
