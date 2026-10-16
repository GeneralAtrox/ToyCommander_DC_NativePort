#include "game.h"

/* Starts the movie decoder for the player. On success the decoder handle is cleared,
 * on failure the decoder error code is returned. */
s32 Lib_MovieInitDecoder(LibMoviePlayer *player)
{
    /* The player pointer lives in a stack slot that is read back after the call. */
    LibMoviePlayer *stack_player = player;
    LibMoviePlayer **frame_slot = &stack_player;
    s32 result;

    result = (s32)Sdk_MovieDecoderStart(1u);
    if (result >= 0) {
        (*frame_slot)->decode_handle = 0;
        return 0;
    }

    return LIB_MOVIE_ERR_DECODER;
}
