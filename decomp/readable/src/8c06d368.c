#include "game.h"

/* Runs the movie player until it reports DONE or an error. A RESTART state is answered
 * with a STOP command, and the loop keeps going. */
s32 Lib_MovieRunLoop(LibMoviePlayer *player)
{
    s32 result = 0;
    s32 command;
    s32 state;

    Lib_MovieSetPendingCommand(LIB_MOVIE_CMD_STEP);

    while (result == 0) {
        command = Lib_MovieGetCommand();
        state = Lib_MovieCommand(player, command);

        if (state == LIB_MOVIE_STATE_DONE) {
            result = LIB_MOVIE_RUN_DONE;
        } else if (state == LIB_MOVIE_STATE_RESTART) {
            Lib_MovieCommand(player, LIB_MOVIE_CMD_STOP);
        } else if (state < 0) {
            result = LIB_MOVIE_RUN_ERROR;
        }
    }

    return result;
}
