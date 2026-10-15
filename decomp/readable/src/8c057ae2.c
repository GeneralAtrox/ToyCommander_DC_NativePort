#include "game.h"

/* 1 when the pass flag g_inPass is exactly 1, else 0. */
s32 Pvr_IsPassOpen(void)
{
    return g_inPass == 1;
}
