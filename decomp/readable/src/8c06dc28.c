#include "game.h"

/* Rounds a buffer pointer up to the next 32-byte boundary. */
static void *Lib_MovieAlignBuffer(void *buffer)
{
    return (void *)(((uintptr_t)buffer + 31) & ~(uintptr_t)31);
}

/* The player's audio_init hook: takes a reference on the movie sound system, creates the audio ring and the two
 * sound buffers, and installs the audio function table. */
s32 Lib_MovieInstallUserHooks(MovieHooks *hooks)
{
    LibMoviePlayer *player;
    LibMovieAudioRing *ring;
    s32 first_user;
    s32 i;

    player = (LibMoviePlayer *)hooks;

    first_user = g_movieAudioUsers == 0;
    g_movieAudioUsers++;
    if (first_user) {
        (void)Sdk_MovieSndStart(1u, 1u);
    }

    ring = (LibMovieAudioRing *)(uintptr_t)(u32)Sdk_MovieSndRingCreate(0u, 0u, LIB_MOVIE_AUDIO_RING_SAMPLES, LIB_MOVIE_AUDIO_RING_BLOCKS, 2, 0u);
    player->audio_ring = ring;
    if (ring != NULL) {
        for (i = 0; i < 2; i++) {
            player->audio_buf_alloc[i] = Mem_Alloc(LIB_MOVIE_AUDIO_BUF_ALLOC);
            player->audio_buf[i] = Lib_MovieAlignBuffer(player->audio_buf_alloc[i]);
        }
    }

    player->audio_init = (LibMovieHookFn)Lib_MovieInstallUserHooks;
    player->audio_shutdown = Lib_MovieAudioShutdown;
    player->audio_open = Lib_MovieAudioOpen;
    player->audio_close = Lib_MovieAudioClose;
    player->audio_update = Lib_MovieAudioUpdate;
    player->audio_start = Lib_MovieAudioStart;
    player->audio_stop = Lib_MovieAudioStop;
    player->get_time = Lib_MovieAudioGetTime;

    return 0;
}
