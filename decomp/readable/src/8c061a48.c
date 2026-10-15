#include "game.h"

/* Loads the X-axis rotation matrix for the given angle into the back bank (xf0..xf15) and finishes the load. */
void Xmtrx_LoadRotX(s32 angle)
{
    f32 sin_value;
    f32 cos_value;

    sh4_frchg();
    sh4_fsca((u32)angle, &sin_value, &cos_value);

    sh4_set_fr(4, sin_value);
    sh4_set_fr(5, cos_value);
    sh4_set_fr(10, 1.0f);
    sh4_set_fr(6, 0.0f);
    sh4_set_fr(2, 0.0f);
    sh4_set_fr(9, 0.0f);
    sh4_set_fr(8, 0.0f);
    sh4_set_fr(0, cos_value);
    sh4_set_fr(1, -sin_value);

    Xmtrx_FinishLoad();
}
