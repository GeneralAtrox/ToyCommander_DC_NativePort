#include "game.h"

/* Multiplies XMTRX by a Y-rotation of the given angle. The angle travels in r4 to Xmtrx_LoadRotY. */
void Xmtrx_RotateY(s32 angle)
{
    Xmtrx_MulLoaded((const void *)(uintptr_t)angle, (XmtrxLoadFn)Xmtrx_LoadRotY, sh4_fr(12));
}
