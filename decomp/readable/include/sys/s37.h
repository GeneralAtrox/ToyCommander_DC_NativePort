/* S37: movie audio (engine library). Lib_MovieInstallUserHooks (the player's audio_init) takes a reference on
 * the movie sound system (g_movieAudioUsers), creates the decode ring and the audio source, and installs the
 * audio hooks: open, close, start, stop, update, get_time, shutdown. Decoded samples go from the ring into two
 * AICA sound-RAM rings (left, right) that two sound channels play; get_time turns the samples played into a
 * frame number for the player's clock. */
#ifndef S37_H
#define S37_H

/* The movie's audio track as the decoder reads it (8c08e13a creates it; 8c08e0ea feeds it chunk data). */
struct LibMovieAudioSource {
    const u8 *data;          /* 0x00: next byte of chunk data */
    u32 unknown_04;
    u32 unknown_08;          /* nonzero once set up */
    u8 unknown_0c[0xc];
    s32 channels;            /* 0x18 */
    u32 unknown_1c;
    s32 bytes_left;          /* 0x20 */
    u8 unknown_24[0x1c];
    s16 format;              /* 0x40: LIB_MOVIE_AUDIO_PCM */
    u8 unknown_42[0xc];
    s16 bits;                /* 0x4e: 8 or 16; LIB_MOVIE_AUDIO_CODEC_BITS = compressed */
};

/* Decoded samples waiting for sound RAM (8c08e22c creates it with 0x9000 samples in 8 blocks). */
struct LibMovieAudioRing {
    u8 *left;                /* 0x00 */
    u8 *right;               /* 0x04 */
    s32 capacity;            /* 0x08: samples */
    s32 written;             /* 0x0c */
    u8 unknown_10[0x8];
    s32 channels;            /* 0x18 */
};

#define LIB_MOVIE_AUDIO_PCM 1
#define LIB_MOVIE_AUDIO_CODEC_BITS 3        /* LibMovieAudioSource.bits: decoded by 8c09784c */
#define LIB_MOVIE_AUDIO_RING_SAMPLES 0x9000
#define LIB_MOVIE_AUDIO_RING_BLOCKS 8
#define LIB_MOVIE_SOUND_RAM_RING 0x10000u   /* bytes of each AICA ring (LibMoviePlayer.sound_ram_left/right) */
#define LIB_MOVIE_AUDIO_BUF_ALLOC 0x12020u  /* LibMoviePlayer.audio_buf_alloc: 0x12000 + alignment */

#endif
