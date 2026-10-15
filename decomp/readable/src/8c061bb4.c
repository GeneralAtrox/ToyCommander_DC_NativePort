#include "game.h"

/* Transforms the point (fr12, fr13, fr14, 1) by the xf0-xf15 matrix and
   writes the result back to fr12..fr15. */
void VecAcc_TransformPoint(void)
{
    f32 point[4];

    point[0] = sh4_fr(12);
    point[1] = sh4_fr(13);
    point[2] = sh4_fr(14);
    point[3] = 1.0f;
    sh4_ftrv(point);
    sh4_set_fr(12, point[0]);
    sh4_set_fr(13, point[1]);
    sh4_set_fr(14, point[2]);
    sh4_set_fr(15, point[3]);
}
