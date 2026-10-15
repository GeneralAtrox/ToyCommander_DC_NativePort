#include "game.h"

/* XMTRX = xf - XMTRX. The differences are computed in the front bank, and frchg makes that bank XMTRX. The
 * translation column takes the rotation's fixed bottom row and w (0, 0, 0, 1), and fr12..fr15 get back the
 * values they had before the call. */
void Xmtrx_RevSubTransform(const Transform *xf)
{
    const Mat3 *rot = &xf->rot;
    f32 saved_fr12 = sh4_fr(12);
    f32 saved_fr13 = sh4_fr(13);
    f32 saved_fr14 = sh4_fr(14);
    f32 saved_fr15 = sh4_fr(15);

    sh4_set_fr(0, rot->row[2].z - sh4_xf(0));
    sh4_set_fr(1, rot->row[1].z - sh4_xf(1));
    sh4_set_fr(2, rot->row[0].z - sh4_xf(2));

    sh4_set_fr(4, rot->row[2].y - sh4_xf(4));
    sh4_set_fr(5, rot->row[1].y - sh4_xf(5));
    sh4_set_fr(6, rot->row[0].y - sh4_xf(6));

    sh4_set_fr(8, rot->row[2].x - sh4_xf(8));
    sh4_set_fr(9, rot->row[1].x - sh4_xf(9));
    sh4_set_fr(10, rot->row[0].x - sh4_xf(10));
    sh4_set_fr(11, xf->pos.x - sh4_xf(11));

    sh4_set_fr(12, sh4_xf(12) - xf->pos.z);
    sh4_set_fr(13, sh4_xf(13) - xf->pos.y);
    sh4_set_fr(14, sh4_xf(14) - sh4_fr(11));

    sh4_set_fr(3, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(15, 1.0f);

    sh4_frchg();

    sh4_set_fr(12, saved_fr12);
    sh4_set_fr(13, saved_fr13);
    sh4_set_fr(14, saved_fr14);
    sh4_set_fr(15, saved_fr15);
}
