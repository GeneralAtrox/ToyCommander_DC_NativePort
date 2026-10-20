#include "game.h"

/* Applies an X rotation by param_2, then a Z rotation by param_1, to the matrix state. */
void fn_8c061aa0(u32 param_1, u32 param_2)
{
    Xmtrx_RotateX((s32)param_2);
    Xmtrx_RotateZ((s32)param_1);
}
