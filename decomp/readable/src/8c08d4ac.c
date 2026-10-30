#include "game.h"

/* Starts a movie after Lib_MovieInit: runs the audio hook, sets up the decoder and, when the player asks
 * for extra memory, allocates it and aligns the pointer to 32 bytes. Returns LIB_MOVIE_STATE_STARTED, or the
 * decoder's error. */
s32 Lib_MovieStart(LibMoviePlayer *player)
{
    void *extra_alloc;
    u32 aligned;
    s32 result;
    u32 t;
    u32 caller_r14;

    /* r14 holds the player for the calls below; the caller's value is put back before returning. */
    caller_r14 = sh4_r(14);
    sh4_set_r(14, (u32)(uintptr_t)player);
    Sdk_MovieSystemInit(1, 2, 1);

    /* The audio hook is also given the words 2 and 1 in r5 and r6. */
    ((s32 (*)(LibMoviePlayer *, u32, u32))player->audio_init)(player, 2u, 1u);

    result = Lib_MovieInitDecoder(player);
    if (result < 0) {
        sh4_set_r(14, caller_r14);
        sh4_set_t(0);
        return result;
    }

    player->extra_alloc = NULL;
    t = player->extra_bytes == 0;
    if (!t) {
        sh4_set_t(t);
        extra_alloc = Mem_Alloc(player->extra_bytes + 0x20u);
        t = sh4_t();
        player->extra_alloc = extra_alloc;
        aligned = ((u32)(uintptr_t)extra_alloc + 0x1fu) & 0xffffffe0u;
        player->extra = (void *)(uintptr_t)aligned;
    }

    player->state = LIB_MOVIE_STATE_STARTED;
    sh4_set_r(14, caller_r14);
    sh4_set_t(t);
    return LIB_MOVIE_STATE_STARTED;
}
