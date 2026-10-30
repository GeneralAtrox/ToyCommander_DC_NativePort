#include "game.h"

/* Loads the inverse rotation of xf into the matrix unit, then sets xf12..xf15 to the negated position of xf
 * transformed by that matrix. */
void Xmtrx_LoadInverseTransform(const Transform *xf)
{
    const Vec3 *pos;

    sh4_set_fr(3, 1.0f);
    Xmtrx_LoadRotInverse(&xf->rot);

    /* The callee hands back the address just past the rotation, which is the position. */
    pos = (const Vec3 *)(uintptr_t)sh4_r(4);
    sh4_set_fr(2, -pos->x);
    sh4_set_fr(1, -pos->y);
    sh4_set_fr(0, -pos->z);
    sh4_ftrv_fv(0);

    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
