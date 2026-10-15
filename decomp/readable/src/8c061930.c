#include "game.h"

/* Copies xf[first..first+3] into fr12..fr15 (a pair move with SZ=1 in the original). */
static void copy_xf_quad_to_fr12(int first)
{
    sh4_fschg();
    sh4_set_fr(12, sh4_xf(first));
    sh4_set_fr(13, sh4_xf(first + 1));
    sh4_set_fr(14, sh4_xf(first + 2));
    sh4_set_fr(15, sh4_xf(first + 3));
    sh4_fschg();
}

/* fr[first+i] = m element - XMTRX entry, for the three rows of one column; the w entry is not subtracted. */
static void subtract_fr12_from_quad(int first)
{
    int i;

    for (i = 0; i < 3; i++) {
        sh4_set_fr(first + i, sh4_fr(first + i) - sh4_fr(12 + i));
    }
}

/* XMTRX = m - XMTRX, element-wise. The result is built in the front bank and frchg makes it XMTRX.
 * Column c of m lands in register group 4*(2-c), with row r in register offset 2-r. The w column (xf3, xf7,
 * xf11) becomes 0 and xf15 becomes 1. fr12..fr15 are the vector accumulator and are preserved. */
void Xmtrx_RevSubMat3(const Mat3 *m)
{
    f32 savedFr12 = sh4_fr(12);
    f32 savedFr13 = sh4_fr(13);
    f32 savedFr14 = sh4_fr(14);
    f32 savedFr15 = sh4_fr(15);
    int first;

    sh4_set_fr(10, m->row[0].x);
    sh4_set_fr(6, m->row[0].y);
    sh4_set_fr(2, m->row[0].z);
    sh4_set_fr(9, m->row[1].x);
    sh4_set_fr(5, m->row[1].y);
    sh4_set_fr(1, m->row[1].z);
    sh4_set_fr(8, m->row[2].x);
    sh4_set_fr(4, m->row[2].y);
    sh4_set_fr(0, m->row[2].z);

    for (first = 0; first < 12; first += 4) {
        copy_xf_quad_to_fr12(first);
        subtract_fr12_from_quad(first);
    }
    copy_xf_quad_to_fr12(12);

    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(15, 1.0f);

    sh4_frchg();
    sh4_set_fr(15, savedFr15);
    sh4_set_fr(14, savedFr14);
    sh4_set_fr(13, savedFr13);
    sh4_set_fr(12, savedFr12);
}
