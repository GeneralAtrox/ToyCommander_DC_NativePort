#include "game.h"

/* Decodes up to `samples` audio samples into the player's ring, handing chunk data to the decoder whenever it
 * runs out. Returns `samples` when everything was decoded; if the chunk read fails, returns the count so far. */
s32 Lib_MovieAudioFill(LibMoviePlayer *player, s32 samples)
{
    u32 remaining = (u32)samples;
    s32 chunk_status;
    u32 chunk_addr;
    u32 chunk_size;

    for (;;) {
        s32 decoded = Lib_MovieAudioDecode(player->audio_source, player->audio_ring, (s32)remaining);
        if ((u32)decoded == remaining) {
            return samples;
        }
        remaining -= (u32)decoded;

        if (player->audio_chunk >= 0) {
            fn_8c08ef34((s32)(uintptr_t)player->reader, player->audio_chunk);
        }

        chunk_status = fn_8c08edbc((s32)(uintptr_t)player->audio_stream,
                                   (u32)(uintptr_t)&player->audio_chunk_data,
                                   (u32)(uintptr_t)&player->audio_chunk_size,
                                   1,
                                   1);
        player->audio_chunk = chunk_status;

        if (chunk_status >= 0) {
            chunk_addr = (u32)(uintptr_t)player->audio_chunk_data;
            chunk_size = player->audio_chunk_size;
        } else if (chunk_status == -1) {
            chunk_addr = 0;
            chunk_size = 0;
        } else {
            return (s32)((u32)samples - remaining);
        }

        fn_8c08e0ea((u32)(uintptr_t)player->audio_source, chunk_addr, chunk_size);
    }
}
