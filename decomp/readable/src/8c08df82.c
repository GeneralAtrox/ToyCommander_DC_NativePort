#include "game.h"

/* Stores a value into the movie parameter slot `index` (the word table that
   follows g_moviePendingCommand at +0x8). Always returns 0. */
u32 Lib_MovieSetParam(s32 index, u32 value)
{
    u32 *params = (u32 *)((u8 *)&g_moviePendingCommand + 0x8);

    params[index] = value;
    return 0;
}
