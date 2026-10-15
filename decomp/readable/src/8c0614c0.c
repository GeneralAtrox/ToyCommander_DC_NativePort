#include "game.h"

/* Loads the inverse rotation of xf into the matrix unit, then sets xf12..xf15 to the negated first row of xf
 * transformed by that matrix. */
void Xmtrx_LoadInverseTransform(const Transform *xf)
{
    Vec3 firstRow;

    sh4_set_fr(3, 1.0f);
    Xmtrx_LoadRotInverse(&xf->rot);

    firstRow = xf->rot.row[0];
    sh4_set_fr(2, -firstRow.x);
    sh4_set_fr(1, -firstRow.y);
    sh4_set_fr(0, -firstRow.z);
    sh4_ftrv_fv(0);

    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
