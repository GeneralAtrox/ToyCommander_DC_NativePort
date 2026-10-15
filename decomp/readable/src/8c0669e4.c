#include "game.h"

/* Points the pad cursor at the first pad slot, then initialises the input library. */
s32 Input_Init(void)
{
    g_pad = g_pads;
    (void)Lib_InputInit();
    return 1;
}
