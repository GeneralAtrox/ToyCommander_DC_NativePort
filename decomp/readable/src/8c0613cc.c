#include "game.h"

/* Loads the rows of m into XMTRX (written to the back bank), with the translation column
 * zeroed and w = 1 in the last row, so that XMTRX * v = m * v. */
void Xmtrx_LoadMat3(const Mat3 *m)
{
    const Vec3 *row0 = &m->row[0];
    const Vec3 *row1 = &m->row[1];
    const Vec3 *row2 = &m->row[2];

    sh4_frchg();
    sh4_set_fr(10, row0->x);
    sh4_set_fr(14, 0.0f);
    sh4_set_fr(6, row0->y);
    sh4_set_fr(13, 0.0f);
    sh4_set_fr(2, row0->z);
    sh4_set_fr(12, 0.0f);
    sh4_set_fr(9, row1->x);
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(5, row1->y);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(1, row1->z);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(8, row2->x);
    sh4_set_fr(15, 1.0f);
    sh4_set_fr(4, row2->y);
    sh4_set_fr(0, row2->z);
    sh4_set_r(4, (u32)(uintptr_t)&row2->z);
    sh4_frchg();
}
