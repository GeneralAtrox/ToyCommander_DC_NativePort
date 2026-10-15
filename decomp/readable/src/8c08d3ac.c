#include "game.h"

/* Returns the next movie command: STOP once the movie has been aborted, otherwise the pending command. */
s32 Lib_MovieGetCommand(void)
{
    if (g_movieAborted != 0u) {
        return LIB_MOVIE_CMD_STOP;
    }
    return Lib_MoviePendingCommand();
}
