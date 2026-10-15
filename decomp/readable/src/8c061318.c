#include "game.h"

/* Scales v to unit length into out when its squared length is above g_vecNormalizeEpsilon, otherwise writes a
 * zero vector. The squared length is the FPU's fipr dot product of v with itself. */
void Vec3_NormalizeOrZero(Vec3 *out, const Vec3 *v)
{
    f32 x;
    f32 y;
    f32 z;
    f32 components[4];
    f32 len_sq;
    f32 inv_len;

    x = v->x;
    y = v->y;
    z = v->z;
    components[0] = x;
    components[1] = y;
    components[2] = z;
    components[3] = 0.0f;
    len_sq = sh4_fipr(components, components);
    if (len_sq > g_vecNormalizeEpsilon) {
        inv_len = sh4_fsrra(len_sq);
        out->x = x * inv_len;
        out->y = y * inv_len;
        out->z = z * inv_len;
        return;
    }
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}
