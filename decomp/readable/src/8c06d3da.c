#include "game.h"

/* Opens the movie player, runs its loop until it finishes, then closes it. Returns the loop's result, or -2 if
 * the player could not be started. */
s32 Lib_MoviePlay(LibMoviePlayer *player)
{
    s32 status;
    s32 loop_result;

    status = Lib_MovieCommand(player, LIB_MOVIE_CMD_START);
    if (status < 0) {
        return -2;
    }
    loop_result = Lib_MovieRunLoop(player);
    (void)Lib_MovieCommand(player, LIB_MOVIE_CMD_CLOSE);
    return loop_result;
}
