#include "game.h"

/* Resets the movie state: clears the word after the pending command and fills the two
 * movie buffers that follow g_movieFrameLag with 0xff bytes. */
void fn_8c08df64(void)
{
    u8 *movieState = (u8 *)&g_movieFrameLag;

    *(u32 *)((u8 *)&g_moviePendingCommand + 0x4) = 0;

    fn_8c08ed9a((u32)(uintptr_t)(movieState + 0x4), 0xffffffffu, 0xd80);
    fn_8c08ed9a((u32)(uintptr_t)(movieState + 0xd84), 0xffffffffu, 0x96);
}
