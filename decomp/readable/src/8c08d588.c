#include "game.h"

/* Called once per movie update: marks the player as reaching the end and returns the next state. */
s32 Lib_MovieAtEnd(LibMoviePlayer *player)
{
    u32 arg_r6 = sh4_r(6);
    u32 arg_r7 = sh4_r(7);
    u32 t;
    s32 step_state;

    player->video_chunk = -1;
    player->state = LIB_MOVIE_STATE_RESTART;

    if ((player->end_flags & LIB_MOVIE_END_STOP) != 0) {
        s32 stop_state;

        sh4_set_t(0);
        stop_state = Lib_MovieCommand(player, LIB_MOVIE_CMD_STOP);
        sh4_set_r(6, arg_r6);
        sh4_set_r(7, arg_r7);
        return stop_state;
    }

    if ((player->mode_flags & LIB_MOVIE_MODE_LOOP) == 0) {
        sh4_set_t(1);
        return player->state;
    }

    player->position = player->start_frame;

    if ((player->mode_flags & 0x10u) != 0) {
        sh4_set_t(0);
        sh4_set_r(6, (u32)(uintptr_t)&player->video_chunk_size);
        sh4_set_r(7, 0u);
        player->video_chunk = Sdk_MovieStreamGetChunk(player->video_stream, &player->video_chunk_data,
                                                      &player->video_chunk_size, 0, player->position);
        arg_r6 = sh4_r(6);
        arg_r7 = sh4_r(7);
        t = sh4_t();
        player->state = LIB_MOVIE_STATE_IDLE;
    } else {
        t = 1;
        player->state = LIB_MOVIE_STATE_2008;
    }

    sh4_set_t(t);
    sh4_set_r(6, arg_r6);
    sh4_set_r(7, arg_r7);
    Lib_MovieSetPendingCommand(LIB_MOVIE_CMD_STEP);
    step_state = Lib_MovieCommand(player, LIB_MOVIE_CMD_STEP);
    sh4_set_r(6, arg_r6);
    sh4_set_r(7, arg_r7);
    return step_state;
}
