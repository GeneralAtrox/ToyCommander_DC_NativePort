#include "game.h"

/* Multiplies XMTRX by the Y-axis rotation for angle: the loader runs through Xmtrx_MulLoaded. */
void Xmtrx_RotateY(s32 angle)
{
    Xmtrx_MulLoaded((const void *)(uintptr_t)angle, (XmtrxLoadFn)Xmtrx_LoadRotY);
}
