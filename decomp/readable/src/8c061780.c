#include "game.h"

/* Adds a transform into the XMTRX matrix (back bank xf0..xf15). The sum is written to the front bank, the bank
 * switch makes it the matrix, and the front registers fr12..fr15 get back the values they had on entry. The
 * matrix holds the rotation transposed and reversed on both axes, the position reversed in the bottom row, and
 * the last column 0, 0, 0, 1. */
void Xmtrx_AddTransform(const Transform *xf)
{
    const Mat3 *rot = &xf->rot;
    const Vec3 *pos = &xf->pos;
    f32 entry[4];
    f32 sum[16];
    s32 i;

    for (i = 0; i < 4; i++) {
        entry[i] = sh4_fr(12 + i);
    }

    sum[0] = rot->row[2].z + sh4_xf(0);
    sum[1] = rot->row[1].z + sh4_xf(1);
    sum[2] = rot->row[0].z + sh4_xf(2);
    sum[3] = 0.0f;
    sum[4] = rot->row[2].y + sh4_xf(4);
    sum[5] = rot->row[1].y + sh4_xf(5);
    sum[6] = rot->row[0].y + sh4_xf(6);
    sum[7] = 0.0f;
    sum[8] = rot->row[2].x + sh4_xf(8);
    sum[9] = rot->row[1].x + sh4_xf(9);
    sum[10] = rot->row[0].x + sh4_xf(10);
    sum[11] = 0.0f;
    sum[12] = sh4_xf(12) + pos->z;
    sum[13] = sh4_xf(13) + pos->y;
    /* The x translation is summed with xf11 first, then added to xf14. */
    sum[14] = sh4_xf(14) + (pos->x + sh4_xf(11));
    sum[15] = 1.0f;

    for (i = 0; i < 16; i++) {
        sh4_set_fr(i, sum[i]);
    }
    sh4_frchg();

    for (i = 0; i < 4; i++) {
        sh4_set_fr(12 + i, entry[i]);
    }
}
