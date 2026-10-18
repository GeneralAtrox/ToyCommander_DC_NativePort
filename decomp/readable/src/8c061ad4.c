#include "game.h"

/* Multiplies XMTRX by a Z-rotation: the loader Xmtrx_LoadRotZ gets the angle as its argument. */
void Xmtrx_RotateZ(s32 angle)
{
    Xmtrx_MulLoaded((const void *)(uintptr_t)(u32)angle,
                    (XmtrxLoadFn)Xmtrx_LoadRotZ,
                    sh4_fr(12));
}
