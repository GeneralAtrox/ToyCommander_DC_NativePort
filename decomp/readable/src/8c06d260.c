#include "game.h"

/* Clears a movie player, points every hook at a no-op stub and installs the two caller callbacks
 * as the event and audio-init hooks. */
s32 Lib_MovieInit(LibMoviePlayer *player, SdkProc eventCallback, SdkProc userCallback)
{
    u32 spill[2];

    /* the original keeps both callbacks in its frame before clearing the player */
    spill[1] = (u32)(uintptr_t)eventCallback;
    spill[0] = (u32)(uintptr_t)userCallback;

    memset(player, 0, sizeof(LibMoviePlayer));

    player->unknown_0b4 = 0;
    player->clock_flags |= 0x4;
    player->clock_flags |= 0x2;
    player->mode_flags |= LIB_MOVIE_MODE_OPENED_EARLY;
    player->mode_flags |= 0x8;
    player->mode_flags |= 0x4;
    player->mode_flags |= 0x2;

    player->start_frame = 0;
    player->position = 0;
    player->frame_limit = -1;
    player->width = LIB_MOVIE_DEFAULT_WIDTH;
    player->height = LIB_MOVIE_DEFAULT_HEIGHT;
    player->unknown_1d0 = 2;
    player->unknown_1d4 = 1;
    player->read_mode = 0;
    player->buffer_bytes = LIB_MOVIE_DEFAULT_BUFFER_BYTES;
    player->prefetch = LIB_MOVIE_PREFETCH_AUTO;

    player->extra_alloc = NULL;
    player->extra_bytes = 0;

    player->max_lag = LIB_MOVIE_DEFAULT_MAX_LAG;

    player->frame_begin = Lib_MovieNopHook;
    player->draw_frame = Lib_MovieNopHook;
    player->start = Lib_MovieNopHook;
    player->close = Lib_MovieNopHook;
    player->open = (LibMovieHookFn)eventCallback;
    player->audio_init = (LibMovieHookFn)userCallback;
    player->audio_shutdown = Lib_MovieNopHook;
    player->audio_open = Lib_MovieNopHook;
    player->audio_close = Lib_MovieNopHook;
    player->audio_update = Lib_MovieNopUpdate;
    player->audio_start = Lib_MovieNopHook;
    player->audio_stop = Lib_MovieNopHook;
    player->get_time = Lib_MovieNopTime;

    return 0;
}
