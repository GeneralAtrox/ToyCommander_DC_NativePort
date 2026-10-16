#include "game.h"

/* Releases the player's decoder handle if one is held, then finishes through Sdk_MovieDecoderShutdown. */
void Lib_MovieFreeDecoder(LibMoviePlayer *player)
{
    void *decode_handle = player->decode_handle;

    if (decode_handle != NULL) {
        Sdk_MovieDecodeRelease((void *)(uintptr_t)((s32)(uintptr_t)decode_handle));
        player->decode_handle = NULL;
    }

    Sdk_MovieDecoderShutdown();
}
