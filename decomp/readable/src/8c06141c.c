#include "game.h"

/* Stores the 3x3 matrix held in the back bank of the FPU registers (xf0-xf15) into out, row by row. */
void Xmtrx_StoreMat3(Mat3 *out)
{
    out->row[0].x = sh4_xf(10);
    out->row[0].y = sh4_xf(6);
    out->row[0].z = sh4_xf(2);
    out->row[1].x = sh4_xf(9);
    out->row[1].y = sh4_xf(5);
    out->row[1].z = sh4_xf(1);
    out->row[2].x = sh4_xf(8);
    out->row[2].y = sh4_xf(4);
    out->row[2].z = sh4_xf(0);
}
