#include "game.h"

/* Transforms the direction in fr12..fr14 by XMTRX. The w component is 0, so translation is ignored;
 * the result replaces fr12..fr14, and fr15 ends up holding the w result. */
void VecAcc_TransformDir(void)
{
    f32 dir[4];

    dir[0] = sh4_fr(12);
    dir[1] = sh4_fr(13);
    dir[2] = sh4_fr(14);
    dir[3] = 0.0f;
    sh4_ftrv(dir);
    sh4_set_fr(12, dir[0]);
    sh4_set_fr(13, dir[1]);
    sh4_set_fr(14, dir[2]);
    sh4_set_fr(15, dir[3]);
}
