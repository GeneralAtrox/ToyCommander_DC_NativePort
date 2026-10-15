#include "game.h"

/* Loads the rotation-about-Y matrix for the given angle into the back-bank matrix, then finishes the load. */
void Xmtrx_LoadRotY(s32 angle)
{
    f32 sin_v;
    f32 cos_v;

    sh4_frchg();
    sh4_set_fr(6, 0.0f);
    sh4_fsca((u32)angle, &sin_v, &cos_v);
    sh4_set_fr(8, sin_v);
    sh4_set_fr(9, cos_v);
    sh4_set_fr(5, 1.0f);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(4, 0.0f);
    sh4_set_fr(10, cos_v);
    sh4_set_fr(0, cos_v);
    sh4_set_fr(2, sin_v);
    sh4_set_fr(9, 0.0f);
    sh4_set_fr(8, -sin_v);
    Xmtrx_FinishLoad();
}
