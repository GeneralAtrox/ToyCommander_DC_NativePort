#include "game.h"

/* Closes the streams, then returns the status that the failed step stored in the frame. */
static s32 close_streams_and_fail(LibMoviePlayer *player, const s32 *status)
{
    Lib_MovieCloseStreams(player);
    return *status;
}

/* Runs the start hook and marks the player as opened. */
static void start_movie(LibMoviePlayer *player)
{
    player->start(player);
    player->state = LIB_MOVIE_STATE_OPENED;
}

/* Opens the movie: calls the open hook unless the player opened early, then the streams and the seek to the start.
 * Any failure after the hook closes the player again. */
s32 Lib_MovieOpen(LibMoviePlayer *player)
{
    s32 last_status;
    s32 opened_here = 0;

    if ((player->mode_flags & LIB_MOVIE_MODE_OPENED_EARLY) == 0) {
        last_status = player->open(player);
        if (last_status < 0) {
            return last_status;
        }
        opened_here = 1;
    }

    last_status = Lib_MovieOpenStreams(player);
    if (last_status < 0) {
        if (opened_here) {
            player->close(player);
        }
        return (s32)0xfffff837u;
    }

    last_status = Lib_MovieSeekStart(player);
    if (last_status < 0) {
        if (opened_here) {
            player->close(player);
        }
        return close_streams_and_fail(player, &last_status);
    }

    if (!opened_here) {
        last_status = player->open(player);
        if (last_status < 0) {
            return close_streams_and_fail(player, &last_status);
        }
    }

    start_movie(player);
    return LIB_MOVIE_STATE_OPENED;
}
