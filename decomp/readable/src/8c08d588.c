#include "game.h"

/* Called once per movie update: marks the player as reaching the end and returns the next state. */
s32 Lib_MovieAtEnd(LibMoviePlayer *player)
{
    player->video_chunk = -1;
    player->state = LIB_MOVIE_STATE_RESTART;

    if ((player->end_flags & LIB_MOVIE_END_STOP) != 0) {
        return Lib_MovieCommand(player, LIB_MOVIE_CMD_STOP);
    }

    if ((player->mode_flags & LIB_MOVIE_MODE_LOOP) == 0) {
        return player->state;
    }

    player->position = player->start_frame;

    if ((player->mode_flags & 0x10u) != 0) {
        player->video_chunk = Sdk_MovieStreamGetChunk(player->video_stream, &player->video_chunk_data, &player->video_chunk_size, 0, player->position);
        player->state = LIB_MOVIE_STATE_IDLE;
    } else {
        player->state = LIB_MOVIE_STATE_2008;
    }

    Lib_MovieSetPendingCommand(LIB_MOVIE_CMD_STEP);
    return Lib_MovieCommand(player, LIB_MOVIE_CMD_STEP);
}
