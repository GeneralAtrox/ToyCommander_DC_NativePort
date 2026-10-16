#include "tc_rt.h"

/* Broken control: ftrv as round-to-nearest would do it (a product beyond the largest float becomes infinity, so
 * inf - inf gives NaN); the game runs with RM = round toward zero, where it saturates at the largest finite value. */
static f32 rn_mul(f32 a, f32 b)
{
    union {
        u32 u;
        f32 f;
    } inf;
    f32 p = a * b;

    inf.u = 0x7f800000u;
    if (p >= 3.4028234e38f) return inf.f;
    if (p <= -3.4028234e38f) return -inf.f;
    return p;
}

static void ftrv_rn(int n)
{
    f32 v[4], out[4];
    int row, k;

    for (k = 0; k < 4; k++) v[k] = sh4_fr(n + k);
    for (row = 0; row < 4; row++) {
        f32 t = rn_mul(sh4_xf(row), v[0]);
        for (k = 1; k < 4; k++) t = t + rn_mul(sh4_xf(row + 4 * k), v[k]);
        out[row] = t;
    }
    for (k = 0; k < 4; k++) sh4_set_fr(n + k, out[k]);
}

static void transpose_transform(void)
{
    sh4_set_fr(11, sh4_fr(6));
    sh4_set_fr(7, sh4_fr(2));
    sh4_set_fr(3, sh4_fr(1));
    sh4_set_fr(6, sh4_fr(9));
    sh4_set_fr(2, sh4_fr(8));
    sh4_set_fr(1, sh4_fr(4));
    sh4_set_fr(9, sh4_fr(11));
    sh4_set_fr(8, sh4_fr(7));
    sh4_set_fr(4, sh4_fr(3));
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    ftrv_rn(0);
    ftrv_rn(4);
    ftrv_rn(8);
}

void fn_8c061e54(void)
{
    TcArgs args = { { 0 } };
    f32 s12 = sh4_fr(12);
    f32 s13 = sh4_fr(13);
    f32 s14 = sh4_fr(14);
    f32 s15 = sh4_fr(15);

    sh4_frchg();
    tc_call(0x8c061520u, &args);
    transpose_transform();
    transpose_transform();
    sh4_frchg();
    sh4_set_fr(15, s15);
    sh4_set_fr(14, s14);
    sh4_set_fr(13, s13);
    sh4_set_fr(12, s12);
}
