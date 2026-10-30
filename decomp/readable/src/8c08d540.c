#include "game.h"

/* Stops and frees a movie player: stops it unless it is already done, releases the decoder, runs the audio
 * shutdown hook, then frees the extra allocation and marks the player closed. Returns the new state. */
s32 Lib_MovieClose(LibMoviePlayer *player)
{
    u32 caller_r14;
    u32 flag;

    caller_r14 = sh4_r(14);
    flag = player->state == LIB_MOVIE_STATE_DONE;
    if (!flag) {
        sh4_set_r(14, (u32)(uintptr_t)player);
        sh4_set_t(flag);
        (void)Lib_MovieStop(player);
        player = (LibMoviePlayer *)(uintptr_t)sh4_r(14);
        flag = sh4_t();
    }

    sh4_set_r(14, (u32)(uintptr_t)player);
    sh4_set_t(flag);
    Lib_MovieFreeDecoder(player);
    player = (LibMoviePlayer *)(uintptr_t)sh4_r(14);

    player->audio_shutdown(player);

    Sdk_MovieSystemShutdown();
    player = (LibMoviePlayer *)(uintptr_t)sh4_r(14);

    flag = player->extra_alloc == NULL;
    if (!flag) {
        sh4_set_t(flag);
        Mem_Free(player->extra_alloc);
        player = (LibMoviePlayer *)(uintptr_t)sh4_r(14);
        flag = sh4_t();
        player->extra_alloc = NULL;
    }

    player->state = LIB_MOVIE_STATE_CLOSED;
    sh4_set_r(14, caller_r14);
    sh4_set_t(flag);
    return LIB_MOVIE_STATE_CLOSED;
}
