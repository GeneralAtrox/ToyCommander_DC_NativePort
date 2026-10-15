#include "game.h"

/* Normalizes v into out. When the squared length is not above g_vecNormalizeEpsilon, out becomes
 * (0, 0, g_vecNormalizeEpsilon) instead. */
void Vec3_NormalizeSafe(Vec3 *out, const Vec3 *v)
{
    f32 vec[4];
    f32 len_sq;
    f32 inv_len;

    /* The SH-4 fipr sums the four products in a fixed order, so it is used for the squared length. */
    vec[0] = v->x;
    vec[1] = v->y;
    vec[2] = v->z;
    vec[3] = 0.0f;
    len_sq = sh4_fipr(vec, vec);

    if (len_sq > g_vecNormalizeEpsilon) {
        inv_len = sh4_fsrra(len_sq);
        out->x = v->x * inv_len;
        out->y = v->y * inv_len;
        out->z = v->z * inv_len;
        return;
    }

    out->x = 0.0f;
    out->y = 0.0f;
    out->z = g_vecNormalizeEpsilon;
}
