#include "game.h"

/* Releases the player's decoder handle if one is held, then finishes through fn_8c097bb0. */
void Lib_MovieFreeDecoder(LibMoviePlayer *player)
{
    void *decode_handle = player->decode_handle;

    if (decode_handle != NULL) {
        fn_8c08e4ba((s32)(uintptr_t)decode_handle);
        player->decode_handle = NULL;
    }

    fn_8c097bb0();
}
