#include "game.h"

/* Stores a value into the movie parameter slot `index` (the word table that
   follows g_moviePendingCommand at +0x8). Always returns 0. */
u32 fn_8c08df82(s32 param_1, u32 param_2)
{
    u32 *params = (u32 *)((u8 *)&g_moviePendingCommand + 0x8);

    params[param_1] = param_2;
    return 0;
}
