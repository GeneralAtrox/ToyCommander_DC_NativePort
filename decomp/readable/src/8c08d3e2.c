#include "game.h"

/* Returns the movie command waiting to be applied (LIB_MOVIE_CMD_*). */
s32 Lib_MoviePendingCommand(void)
{
    return g_moviePendingCommand;
}
