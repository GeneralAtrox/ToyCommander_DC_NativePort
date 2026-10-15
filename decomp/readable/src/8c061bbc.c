#include "game.h"

/* Transforms point v by XMTRX (w = 1) and stores the result in out. */
void Xmtrx_TransformPoint(Vec3 *out, const Vec3 *v)
{
    f32 coords[4];

    /* FTRV reads the vector in reverse order (z, y, x, w). */
    coords[3] = 1.0f;
    coords[2] = v->x;
    coords[1] = v->y;
    coords[0] = v->z;
    sh4_ftrv(coords);
    out->z = coords[0];
    out->y = coords[1];
    out->x = coords[2];
}
