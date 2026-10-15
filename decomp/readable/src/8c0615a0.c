#include "game.h"

/* Swaps two entries of the xf0-xf15 back-bank matrix. */
static void swap_xf(s32 a, s32 b)
{
    f32 tmp = sh4_xf(a);

    sh4_set_xf(a, sh4_xf(b));
    sh4_set_xf(b, tmp);
}

/* Transposes the 3x3 block in the top-left of the xf0-xf15 matrix (index = row * 4 + col)
   and clears column 3 of those rows. */
void Xmtrx_TransposeRotation(void)
{
    s32 row;
    s32 col;

    for (row = 0; row < 3; row++) {
        for (col = row + 1; col < 3; col++) {
            swap_xf(row * 4 + col, col * 4 + row);
        }
    }
    for (row = 0; row < 3; row++) {
        sh4_set_xf(row * 4 + 3, 0.0f);
    }
}
