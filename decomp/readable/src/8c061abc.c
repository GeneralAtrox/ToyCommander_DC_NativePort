#include "game.h"

/* Multiplies XMTRX by the rotation about X, loaded with the angle as its argument. */
void Xmtrx_RotateX(s32 angle)
{
    Xmtrx_MulLoaded((const void *)(uintptr_t)angle, (XmtrxLoadFn)Xmtrx_LoadRotX, sh4_fr(12));
}
