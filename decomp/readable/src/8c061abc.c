#include "game.h"

void Xmtrx_RotateX(s32 angle)
{
    /* The loader Xmtrx_LoadRotX is passed by name; the angle is handed to it as the argument. */
    Xmtrx_MulLoaded((const void *)(uintptr_t)(u32)angle, (XmtrxLoadFn)Xmtrx_LoadRotX);
}
