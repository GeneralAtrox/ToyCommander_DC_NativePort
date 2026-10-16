#include "game.h"

/* Stores one word into a frame slot of this function. */
static void store_frame_word(u32 *slot, u32 value)
{
    *slot = value;
}

/* Stops a movie: runs its close hook, closes its streams, then marks it done. Returns the new state. */
s32 Lib_MovieStop(LibMoviePlayer *player)
{
    u32 saved_player;
    u32 zero_word;

    store_frame_word(&saved_player, (u32)(uintptr_t)player);
    store_frame_word(&zero_word, 0u);

    (void)player->close(player);
    Lib_MovieCloseStreams(player);

    player->state = LIB_MOVIE_STATE_DONE;
    return LIB_MOVIE_STATE_DONE;
}
