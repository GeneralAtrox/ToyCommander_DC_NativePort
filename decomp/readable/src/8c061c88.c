#include "game.h"

/* Determinant-style sum of six products of the 3x3 block read from xf0..xf10. The operations keep the original
 * order, so the float result is bit-identical. The result is returned in fr0; the other fr registers keep the
 * intermediate values the original leaves behind. */
f32 Xmtrx_Determinant(void)
{
    f32 m0 = sh4_xf(0);
    f32 m1 = sh4_xf(1);
    f32 m2 = sh4_xf(2);
    f32 m4 = sh4_xf(4);
    f32 m5 = sh4_xf(5);
    f32 m6 = sh4_xf(6);
    f32 m8 = sh4_xf(8);
    f32 m9 = sh4_xf(9);
    f32 m10 = sh4_xf(10);
    f32 pos_a;
    f32 pos_b;
    f32 neg_a;
    f32 neg_b;
    f32 pos_c;
    f32 neg_c;
    f32 partial;
    f32 result;

    pos_a = (m10 * m5) * m0;
    pos_b = (m9 * m4) * m1;
    neg_a = (m6 * m9) * m0;
    neg_b = (m8 * m5) * m2;
    pos_c = (m8 * m6) * m1;
    neg_c = (m1 * m4) * m10;

    partial = (pos_a + pos_b) - (neg_a + neg_b);
    result = (pos_c - neg_c) + partial;

    sh4_set_fr(1, m1);
    sh4_set_fr(2, m2);
    sh4_set_fr(3, neg_c);
    sh4_set_fr(4, m4);
    sh4_set_fr(5, m5);
    sh4_set_fr(6, m6);
    sh4_set_fr(7, neg_a + neg_b);
    sh4_set_fr(8, m8);
    sh4_set_fr(9, m9);
    sh4_set_fr(10, m10);
    sh4_set_fr(11, partial);
    sh4_set_fr(0, result);
    return result;
}
