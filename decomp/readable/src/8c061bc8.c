#include "game.h"

/* Transforms a direction by the current XMTRX matrix (w = 0, so translation is ignored).
 * The FPU vector is loaded and stored in reversed component order (z, y, x, w). */
void Xmtrx_TransformDir(Vec3 *out, const Vec3 *v)
{
    f32 vec[4];

    vec[0] = v->z;
    vec[1] = v->y;
    vec[2] = v->x;
    vec[3] = 0.0f;
    sh4_ftrv(vec);
    out->z = vec[0];
    out->y = vec[1];
    out->x = vec[2];
}
