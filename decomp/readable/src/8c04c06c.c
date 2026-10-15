#include "game.h"

/* Sets the border colour from an ARGB value; the kernel's result is not used. */
s32 Gfx_SetBorderColor(u32 argb)
{
    kmSetBorderColor(argb);

    return 0;
}
