#include "game.h"

/* Inverts the transform in XMTRX: adjugate scaled by 1 / determinant. */
void Xmtrx_Invert(const void *pass_r4)
{
    f32 determinant;
    f32 inverse_determinant;

    Xmtrx_Determinant();
    determinant = sh4_fr(0);
    Xmtrx_Adjugate();
    inverse_determinant = 1.0f / determinant;
    Xmtrx_Scale(inverse_determinant, pass_r4);
}
