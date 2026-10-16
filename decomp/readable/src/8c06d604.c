#include "game.h"

/* Sound RAM or a sound channel is missing: clear the sound RAM pointers and report it. */
static void movie_audio_report_failure(LibMoviePlayer *player)
{
    player->sound_ram_left = 0u;
    player->sound_ram_right = 0u;
    sh4_set_r(14, sh4_r(14));
    (void)Debug_Alert(g_errorStream, g_strInitMovieSoundFailed, 0u, 0);
}

/* The right channel of a stereo movie, on the second half of the sound RAM. 0 when no channel is free. */
static s32 movie_audio_start_right(LibMoviePlayer *player, LibSoundSample *sample)
{
    s32 right_channel;

    SoundChan_SetPan(player->channel[0], 0x7f);
    player->sound_ram_right = player->sound_ram_left + 0x20000u;
    right_channel = SoundChan_Alloc();
    player->channel[1] = (s8)right_channel;
    if (player->channel[1] == -1) {
        SoundChan_Clear(player->channel[0]);
        return 0;
    }
    sample->data = (void *)(uintptr_t)player->sound_ram_right;
    SoundChan_Setup(player->channel[1], sample);
    SoundChan_SetVolume(player->channel[1], 0x7f);
    SoundChan_SetPan(player->channel[1], 0);
    return 1;
}

/* Starts the left channel on the sound RAM (and the right one for stereo). 0 when a channel is missing. */
static s32 movie_audio_start_channels(LibMoviePlayer *player)
{
    LibSoundSample sample;

    player->channel[0] = (s8)SoundChan_Alloc();
    if (player->channel[0] == -1) {
        return 0;
    }
    sample.format = LIB_SOUND_FORMAT_16BIT;
    sample.sampleRate = player->audio_rate;
    /* The whole sound RAM allocation: both channels' halves. */
    sample.dataBytes = 0x20000u;
    sample.data = (void *)(uintptr_t)player->sound_ram_left;
    SoundChan_Setup(player->channel[0], &sample);
    SoundChan_SetVolume(player->channel[0], 0x7f);
    if (player->audio_channels == 1) {
        SoundChan_SetPan(player->channel[0], 0x40);
        player->sound_ram_right = 0u;
        return 1;
    }
    return movie_audio_start_right(player, &sample);
}

/* One sample buffer of the ring: 0x12000 bytes, aligned to 32; the raw block is kept in audio_buf_alloc. */
static void movie_audio_alloc_buffer(LibMoviePlayer *player, s32 index)
{
    u32 block = (u32)(uintptr_t)Mem_Alloc(LIB_MOVIE_AUDIO_BUF_ALLOC);

    player->audio_buf_alloc[index] = (void *)(uintptr_t)block;
    player->audio_buf[index] = (void *)(uintptr_t)((block + 0x1fu) & 0xffffffe0u);
}

/* Opens the movie's audio track: the sample ring, the decoder and its source, and the sound channels. */
s32 Lib_MovieAudioOpen(LibMoviePlayer *player)
{
    s32 stream_pos = 0;
    s32 frame_bytes;
    s32 format;
    s32 decoder;
    s32 ring_mode;
    s32 update_samples;
    u32 product;
    u32 was_no_audio;

    Sdk_MovieGetStreamInfo(player->video_stream, player->audio_stream, &player->fps, &stream_pos);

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
        player->audio_ring = Sdk_MovieSndRingCreate(0u, 0u, LIB_MOVIE_AUDIO_RING_SAMPLES,
                                                    LIB_MOVIE_AUDIO_RING_BLOCKS, 2, 0u);
        if (player->audio_ring != NULL) {
            movie_audio_alloc_buffer(player, 0);
            movie_audio_alloc_buffer(player, 1);
        }
    }

    decoder = Sdk_MovieSndDecoderOpen(player->audio_stream, &player->audio_channels,
                                      &player->audio_rate, &frame_bytes, &format);
    if (decoder == 0) {
        return 0;
    }
    if (player->audio_source == NULL) {
        player->audio_source = Sdk_MovieSndSourceCreate((u32)decoder, -1, 0u);
        if (player->audio_source == NULL) {
            return 0;
        }
    }

    ring_mode = 0x10;
    if (format == LIB_MOVIE_AUDIO_PCM
        && Shc_DivS32(player->audio_channels, frame_bytes) == player->audio_rate) {
        ring_mode = 8;
    }
    Sdk_MovieSndRingSetup(player->audio_ring, player->audio_buf[0], player->audio_buf[1],
                          LIB_MOVIE_AUDIO_RING_SAMPLES, ring_mode,
                          player->audio_channels, player->audio_rate);

    if (player->audio_stream != NULL) {
        Sdk_MovieSndSourceFeed(player->audio_source, player->audio_buf[0], 0u);
        if (player->position > 0) {
            product = (u32)player->audio_rate * (u32)player->position;
            update_samples = Shc_DivS32(player->fps, (s32)product);
            if (update_samples > 0) {
                was_no_audio = ((player->mode_flags & LIB_MOVIE_MODE_NO_AUDIO) != 0) ? 1u : 0u;
                player->mode_flags = (u8)(player->mode_flags | LIB_MOVIE_MODE_NO_AUDIO);
                (void)Lib_MovieAudioUpdate(player, update_samples);
                (void)Shc_BitfieldStore(was_no_audio, 0x901u, LIB_MOVIE_FLAGS_WORD(player));
            }
        }
    }

    if (amHeapAlloc((void **)&player->sound_ram_left, (u32)player->audio_channels << 17,
                    4u, 2u, NULL) == 0) {
        movie_audio_report_failure(player);
        return 0;
    }
    if (movie_audio_start_channels(player) == 0) {
        amHeapFree((void *)(uintptr_t)player->sound_ram_left);
        movie_audio_report_failure(player);
        return 0;
    }

    player->last_read_pos = 0u;
    player->samples_played = 0;
    player->samples_written = 0u;
    return 0;
}
