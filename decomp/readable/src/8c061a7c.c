#include "game.h"

/* Loads a Z-axis rotation matrix for the given angle into the back-bank matrix (xf0..xf15),
 * then hands off to Xmtrx_FinishLoad. The sin/cos pair comes from fsca. */
void Xmtrx_LoadRotZ(s32 angle)
{
    f32 sin_value;
    f32 cos_value;

    sh4_frchg();
    sh4_set_fr(2, 0.0f);
    sh4_fsca((u32)angle, &sin_value, &cos_value);
    sh4_set_fr(4, sin_value);
    sh4_set_fr(5, cos_value);
    sh4_set_fr(1, 0.0f);
    sh4_set_fr(8, 0.0f);
    sh4_set_fr(0, 1.0f);
    sh4_set_fr(10, cos_value);
    sh4_set_fr(6, sin_value);
    sh4_set_fr(9, sin_value);
    sh4_set_fr(6, -sh4_fr(6));
    sh4_set_fr(4, 0.0f);

    Xmtrx_FinishLoad();
}
