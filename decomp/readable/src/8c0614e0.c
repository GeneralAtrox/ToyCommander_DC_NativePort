#include "game.h"

/* Stores the transform held in the back-bank FPU registers (xf0-xf15) into out: the rotation
   rows from xf0-xf10 and the position from xf12-xf14 (the vector accumulator's registers). */
void Xmtrx_StoreTransform(Transform *out)
{
    out->rot.row[0].x = sh4_xf(10);
    out->rot.row[0].y = sh4_xf(6);
    out->rot.row[0].z = sh4_xf(2);
    out->rot.row[1].x = sh4_xf(9);
    out->rot.row[1].y = sh4_xf(5);
    out->rot.row[1].z = sh4_xf(1);
    out->rot.row[2].x = sh4_xf(8);
    out->rot.row[2].y = sh4_xf(4);
    out->rot.row[2].z = sh4_xf(0);
    out->pos.x = sh4_xf(14);
    out->pos.y = sh4_xf(13);
    out->pos.z = sh4_xf(12);
}
