#include "game.h"

/* Allocates the two audio buffers, each aligned to 32 bytes inside its allocation. */
static void movie_audio_alloc_buffers(LibMoviePlayer *player)
{
    s32 i;
    u32 addr;

    for (i = 0; i < 2; i++) {
        player->audio_buf_alloc[i] = Mem_Alloc(LIB_MOVIE_AUDIO_BUF_ALLOC);
        addr = (u32)(uintptr_t)player->audio_buf_alloc[i];
        player->audio_buf[i] = (void *)(uintptr_t)((addr + 0x1fu) & 0xffffffe0u);
    }
}

/* Allocates the AICA sound RAM and sets up the sound channels. Returns 0 on failure. */
static s32 movie_audio_start_channels(LibMoviePlayer *player)
{
    LibSoundSample sample = {0};

    if (amHeapAlloc((void **)&player->sound_ram_left, (u32)player->audio_channels << 17, 4u, 2u,
                    NULL) == 0) {
        return 0;
    }

    player->channel[0] = (s8)SoundChan_Alloc();
    if (player->channel[0] == -1) {
        amHeapFree((void *)(uintptr_t)player->sound_ram_left);
        return 0;
    }

    sample.format = LIB_SOUND_FORMAT_16BIT;
    sample.sampleRate = player->audio_rate;
    sample.dataBytes = 0x20000u;
    sample.data = (void *)(uintptr_t)player->sound_ram_left;
    SoundChan_Setup(player->channel[0], &sample);
    SoundChan_SetVolume(player->channel[0], 0x7f);

    if (player->audio_channels == 1) {
        SoundChan_SetPan(player->channel[0], 0x40);
        player->sound_ram_right = 0;
        return 1;
    }

    SoundChan_SetPan(player->channel[0], 0x7f);
    player->sound_ram_right = player->sound_ram_left + 0x20000u;

    player->channel[1] = (s8)SoundChan_Alloc();
    if (player->channel[1] == -1) {
        SoundChan_Clear(player->channel[0]);
        amHeapFree((void *)(uintptr_t)player->sound_ram_left);
        return 0;
    }

    sample.data = (void *)(uintptr_t)player->sound_ram_right;
    SoundChan_Setup(player->channel[1], &sample);
    SoundChan_SetVolume(player->channel[1], 0x7f);
    SoundChan_SetPan(player->channel[1], 0);
    return 1;
}

/* Opens the movie's audio: the decoder, the sample rings and buffers, and the AICA sound channels.
 * Returns 0 in every case (the result is not used by the caller). */
s32 Lib_MovieAudioOpen(LibMoviePlayer *player)
{
    s32 stream_pos = 0;
    s32 frame_bytes = 0;
    s32 format = 0;
    s32 decoder;
    s32 rate_matches = 0;
    s32 ring_mode;
    s32 sample_pos;
    u32 was_no_audio;

    fn_8c08e672((s32)(uintptr_t)player->video_stream, (s32)(uintptr_t)player->audio_stream,
                (u32)(uintptr_t)&player->fps, (u32)(uintptr_t)&stream_pos);

    player->audio_feed_bytes = LIB_MOVIE_AUDIO_FEED_BYTES;
    player->audio_block = 0;
    player->audio_chunk = -1;

    if ((player->mode_flags & LIB_MOVIE_MODE_NO_AUDIO) != 0) {
        return 0;
    }
    if (player->audio_stream == NULL) {
        return 0;
    }

    if (player->audio_ring == NULL) {
        player->audio_ring = (LibMovieAudioRing *)(uintptr_t)fn_8c08e22c(
            0u, 0u, LIB_MOVIE_AUDIO_RING_SAMPLES, LIB_MOVIE_AUDIO_RING_BLOCKS, 2, 0);
        if (player->audio_ring != NULL) {
            movie_audio_alloc_buffers(player);
        }
    }

    decoder = fn_8c08e59c((s32)(uintptr_t)player->audio_stream,
                          (u32)(uintptr_t)&player->audio_channels,
                          (u32)(uintptr_t)&player->audio_rate,
                          (u32)(uintptr_t)&frame_bytes,
                          (u32)(uintptr_t)&format);
    if (decoder == 0) {
        return 0;
    }

    if (player->audio_source == NULL) {
        player->audio_source = (LibMovieAudioSource *)(uintptr_t)fn_8c08e13a(
            (u32)decoder, 0xffffffffu, 0u);
        if (player->audio_source == NULL) {
            return 0;
        }
    }

    if (format == LIB_MOVIE_AUDIO_PCM) {
        if (Shc_DivS32(player->audio_channels, frame_bytes) == player->audio_rate) {
            rate_matches = 1;
        }
    }

    ring_mode = (rate_matches != 0) ? 8 : 0x10;
    fn_8c08e1d0((u32)(uintptr_t)player->audio_ring,
                (s32)(uintptr_t)player->audio_buf[0], (s32)(uintptr_t)player->audio_buf[1],
                LIB_MOVIE_AUDIO_RING_SAMPLES, ring_mode,
                player->audio_channels, player->audio_rate);

    if (player->audio_stream != NULL) {
        fn_8c08e0ea((u32)(uintptr_t)player->audio_source, (u32)(uintptr_t)player->audio_buf[0], 0u);

        if (player->position > 0) {
            sample_pos = Shc_DivS32(player->fps,
                                    (s32)((u32)player->audio_rate * (u32)player->position));
            if (sample_pos > 0) {
                was_no_audio = ((player->mode_flags & LIB_MOVIE_MODE_NO_AUDIO) != 0) ? 1u : 0u;
                player->mode_flags |= LIB_MOVIE_MODE_NO_AUDIO;
                Lib_MovieAudioUpdate(player, sample_pos);
                /* Word at +0xb8 covers sync_flags, end_flags, mode_flags and clock_flags. */
                Shc_BitfieldStore(was_no_audio, 0x901u, (u32 *)((u8 *)player + 0xb8));
            }
        }
    }

    if (!movie_audio_start_channels(player)) {
        player->sound_ram_left = 0;
        player->sound_ram_right = 0;
        sh4_set_r(14, sh4_r(14));
        Debug_Alert(g_errorStream, g_strInitMovieSoundFailed, 0u, 0);
        return 0;
    }

    player->last_read_pos = 0;
    player->samples_played = 0;
    player->samples_written = 0;
    return 0;
}
