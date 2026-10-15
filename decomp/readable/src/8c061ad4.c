#include "game.h"

/* Rotates the transform in XMTRX about Z by angle: multiplies XMTRX by the Z-rotation loaded by Xmtrx_LoadRotZ. */
void Xmtrx_RotateZ(s32 angle)
{
    Xmtrx_MulLoaded((const void *)(uintptr_t)angle, (XmtrxLoadFn)Xmtrx_LoadRotZ);
}
