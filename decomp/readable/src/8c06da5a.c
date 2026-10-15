#include "game.h"

/* Zeroes the first word of each 0x20-byte line of the operand cache RAM. */
static void ClearOperandCache(void)
{
    u8 *cache = (u8 *)(uintptr_t)OPERAND_CACHE_RAM;
    u32 offset;

    for (offset = 0u; offset < OPERAND_CACHE_RAM_SIZE; offset += 0x20u) {
        *(u32 *)(cache + offset) = 0u;
    }
}

/* Movie with the no-audio mode bit: fetches the next audio chunk and hands it to the reader. */
static void MovieAudioUpdateChunk(LibMoviePlayer *player)
{
    player->audio_chunk = fn_8c08edbc((s32)(uintptr_t)player->audio_stream,
                                      (u32)(uintptr_t)&player->audio_chunk_data,
                                      (u32)(uintptr_t)&player->audio_chunk_size,
                                      1,
                                      1);
    if (player->audio_chunk < 0) {
        return;
    }
    if ((player->mode_flags & 0x10u) != 0u) {
        return;
    }
    fn_8c08ef34((s32)(uintptr_t)player->reader, player->audio_chunk);
}

/* Per-frame audio update of a movie: decodes audio into the sample ring, then writes one block of
 * LIB_MOVIE_AUDIO_FEED_BYTES to sound RAM when enough is buffered. */
s32 Lib_MovieAudioUpdate(LibMoviePlayer *player, s32 samples)
{
    void **audio_bufs;
    u32 buffered;
    u32 offset;
    u32 next_block;
    s32 avail;

    Sound_Update(NULL);

    if (player->audio_stream == NULL) {
        return 0;
    }

    if ((player->mode_flags & LIB_MOVIE_MODE_NO_AUDIO) != 0u) {
        MovieAudioUpdateChunk(player);
        return 0;
    }

    avail = (s32)(LIB_MOVIE_AUDIO_RING_SAMPLES - (u32)player->audio_pending);
    if (samples > avail) {
        samples = avail;
    }

    if (samples != 0) {
        s32 filled = Lib_MovieAudioFill(player, samples);

        if (filled != 0) {
            if ((player->mode_flags & LIB_MOVIE_MODE_NO_AUDIO) == 0u) {
                player->audio_pending = (s32)((u32)player->audio_pending + (u32)filled);
            }
            ClearOperandCache();
        }
    }

    if (player->audio_pending < LIB_MOVIE_AUDIO_FEED_BYTES) {
        return 0;
    }

    Lib_MovieAudioUpdatePos(player);

    buffered = (u32)player->samples_played - player->samples_written + LIB_MOVIE_SOUND_RAM_RING;
    if ((s32)buffered < LIB_MOVIE_AUDIO_FEED_BYTES) {
        return 0;
    }

    audio_bufs = player->audio_buf;
    offset = (u32)player->audio_block << 13;
    Lib_MovieAudioWrite(player,
                        (const u8 *)audio_bufs[0] + offset,
                        (const u8 *)audio_bufs[1] + offset,
                        LIB_MOVIE_AUDIO_FEED_BYTES);

    /* audio_block cycles through 0..8 */
    next_block = (u32)player->audio_block + 1u;
    player->audio_block = (s32)next_block;
    if ((s32)next_block >= 9) {
        player->audio_block = 0;
    }

    player->audio_pending = (s32)((u32)player->audio_pending - LIB_MOVIE_AUDIO_FEED_BYTES);
    return 0;
}
