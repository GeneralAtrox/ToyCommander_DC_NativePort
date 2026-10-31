#include "game.h"

/* Resets the movie state: clears the word after the pending command and fills the two
 * movie buffers that follow g_movieFrameLag with 0xff bytes. */
void Lib_MovieReset(void)
{
    u8 *movieState = (u8 *)&g_movieFrameLag;

    *(u32 *)((u8 *)&g_moviePendingCommand + 0x4) = 0;

    Lib_MemFill(movieState + 0x4, 0xffffffffu, 0xd80);
    Lib_MemFill(movieState + 0xd84, 0xffffffffu, 0x96);
}
