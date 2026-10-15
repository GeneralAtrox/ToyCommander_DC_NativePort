#include "game.h"

/* Builds a rotation matrix from Euler angles, applied in Y, X, Z order. */
void Xmtrx_LoadRotYXZ(s32 angle_x, s32 angle_y, s32 angle_z)
{
    Xmtrx_LoadRotY(angle_y);
    Xmtrx_RotateX(angle_x);
    Xmtrx_RotateZ(angle_z);
}
