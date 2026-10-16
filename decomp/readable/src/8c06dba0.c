#include "game.h"

/* Frees a player's audio buffers and sound ring and drops its reference to the movie sound system; the last
 * user to go shuts the system down. */
s32 Lib_MovieAudioShutdown(LibMoviePlayer *player)
{
    if (player->audio_ring != NULL) {
        if (player->audio_buf_alloc[0] != NULL) {
            Mem_Free(player->audio_buf_alloc[0]);
            player->audio_buf_alloc[0] = NULL;
        }
        if (player->audio_buf_alloc[1] != NULL) {
            Mem_Free(player->audio_buf_alloc[1]);
            player->audio_buf_alloc[1] = NULL;
        }
        Sdk_MovieSndRingFree((void *)(uintptr_t)((s32)(uintptr_t)player->audio_ring));
        player->audio_ring = NULL;
    }

    g_movieAudioUsers -= 1;
    if (g_movieAudioUsers == 0) {
        Sdk_MovieSndStop();
    }
    return 0;
}
