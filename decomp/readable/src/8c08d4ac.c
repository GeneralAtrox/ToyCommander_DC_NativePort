#include "game.h"

/* Starts a movie after Lib_MovieInit: runs the audio hook, sets up the decoder and, when the player asks
 * for extra memory, allocates it and aligns the pointer to 32 bytes. Returns LIB_MOVIE_STATE_STARTED, or the
 * decoder's error. */
s32 Lib_MovieStart(LibMoviePlayer *player)
{
    void *extra_alloc;
    u32 aligned;
    s32 result;

    Sdk_MovieSystemInit(1, 2, 1);

    player->audio_init(player);

    result = Lib_MovieInitDecoder(player);
    if (result < 0) {
        return result;
    }

    player->extra_alloc = NULL;
    if (player->extra_bytes != 0) {
        extra_alloc = Mem_Alloc(player->extra_bytes + 0x20u);
        player->extra_alloc = extra_alloc;
        aligned = ((u32)(uintptr_t)extra_alloc + 0x1fu) & 0xffffffe0u;
        player->extra = (void *)(uintptr_t)aligned;
    }

    player->state = LIB_MOVIE_STATE_STARTED;
    return LIB_MOVIE_STATE_STARTED;
}
