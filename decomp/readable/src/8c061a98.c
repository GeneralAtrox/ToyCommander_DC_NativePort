#include "game.h"

/* Rotates the current matrix by Y, then X, then Z (Y applied first). */
void Xmtrx_RotateYXZ(s32 angle_x, s32 angle_y, s32 angle_z)
{
    Xmtrx_RotateY(angle_y);
    Xmtrx_RotateX(angle_x);
    Xmtrx_RotateZ(angle_z);
}
