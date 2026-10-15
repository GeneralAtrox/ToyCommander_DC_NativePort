#include "game.h"

/* Stops and frees a movie player: stops it unless it is already done, releases the decoder, runs the audio
 * shutdown hook, then frees the extra allocation and marks the player closed. */
void Lib_MovieClose(LibMoviePlayer *player)
{
    if (player->state != LIB_MOVIE_STATE_DONE) {
        Lib_MovieStop(player);
    }

    Lib_MovieFreeDecoder(player);

    player->audio_shutdown(player);

    fn_8c098f66();

    if (player->extra_alloc != NULL) {
        Mem_Free(player->extra_alloc);
        player->extra_alloc = NULL;
    }

    player->state = LIB_MOVIE_STATE_CLOSED;
}
