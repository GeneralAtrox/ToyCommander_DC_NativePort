#include "game.h"

/* Loads the transpose of a 3x3 rotation into the back register bank (xf0..xf10) as a 4x4 matrix
 * with a zero translation column and a unit corner. */
void Xmtrx_LoadRotInverse(const Mat3 *rot)
{
    sh4_frchg();
    sh4_set_fr(10, rot->row[0].x);
    sh4_set_fr(14, 0.0f);
    sh4_set_fr(9, rot->row[0].y);
    sh4_set_fr(13, 0.0f);
    sh4_set_fr(8, rot->row[0].z);
    sh4_set_fr(12, 0.0f);
    sh4_set_fr(6, rot->row[1].x);
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(5, rot->row[1].y);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(4, rot->row[1].z);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(2, rot->row[2].x);
    sh4_set_fr(15, 1.0f);
    sh4_set_fr(1, rot->row[2].y);
    sh4_set_fr(0, rot->row[2].z);
    /* The caller's pointer is left just past the matrix. */
    sh4_set_r(4, (u32)(uintptr_t)(rot + 1));
    sh4_frchg();
}
