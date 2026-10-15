#include "game.h"

/* Loads a Transform into the XF bank as a 4x4 matrix for FTRV: the rotation, the position in the last
 * column and a w of 1. */
void Xmtrx_LoadTransform(const Transform *xf)
{
    sh4_frchg();
    sh4_set_fr(10, xf->rot.row[0].x);
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(6, xf->rot.row[0].y);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(2, xf->rot.row[0].z);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(9, xf->rot.row[1].x);
    sh4_set_fr(15, 1.0f);
    sh4_set_fr(5, xf->rot.row[1].y);
    sh4_set_fr(1, xf->rot.row[1].z);
    sh4_set_fr(8, xf->rot.row[2].x);
    sh4_set_fr(4, xf->rot.row[2].y);
    sh4_set_fr(0, xf->rot.row[2].z);
    sh4_set_fr(14, xf->pos.x);
    sh4_set_fr(13, xf->pos.y);
    sh4_set_fr(12, xf->pos.z);
    sh4_frchg();
}
