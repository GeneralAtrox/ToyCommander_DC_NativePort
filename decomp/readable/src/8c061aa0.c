#include "game.h"

/* Applies an X rotation by param_2, then a Z rotation by param_1, to the matrix state. */
void Xmtrx_RotateXZ(s32 angle_z, s32 angle_x)
{
    u32 param_1 = angle_z;
    u32 param_2 = angle_x;
    Xmtrx_RotateX((s32)param_2);
    Xmtrx_RotateZ((s32)param_1);
}
