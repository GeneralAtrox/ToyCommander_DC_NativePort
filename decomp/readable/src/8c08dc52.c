#include "game.h"

/* Next 8-bit sample of the stream: the unsigned byte biased to signed. Silence (0) when there is no data. */
static u8 read_8bit(const u8 **src)
{
    u8 sample;

    if (*src == NULL) {
        return 0;
    }
    sample = (u8)(**src + 128u);
    *src += 1;
    return sample;
}

/* Next 16-bit little-endian sample of the stream. Silence (0) when there is no data. */
static u16 read_16bit(const u8 **src)
{
    const u8 *p = *src;
    u16 sample;

    if (p == NULL) {
        return 0;
    }
    sample = (u16)(p[0] | (p[1] << 8));
    *src = p + 2;
    return sample;
}

/* Writes count 8-bit samples to left (and to right when stereo); returns the advanced stream. */
static const u8 *decode_8bit(u8 *left, u8 *right, const u8 *src, u32 count, s32 channels)
{
    if (channels == 1) {
        for (; count != 0; count--) {
            *left++ = read_8bit(&src);
        }
    } else if (channels == 2) {
        for (; count != 0; count--) {
            *left++ = read_8bit(&src);
            *right++ = read_8bit(&src);
        }
    }
    return src;
}

/* Writes count 16-bit samples to left (and to right when stereo); returns the advanced stream. */
static const u8 *decode_16bit(u8 *left, u8 *right, const u8 *src, u32 count, s32 channels)
{
    if (channels == 1) {
        for (; count != 0; count--) {
            *(u16 *)left = read_16bit(&src);
            left += 2;
        }
    } else if (channels == 2) {
        for (; count != 0; count--) {
            *(u16 *)left = read_16bit(&src);
            left += 2;
            *(u16 *)right = read_16bit(&src);
            right += 2;
        }
    }
    return src;
}

/* Uncompressed (PCM) source: copies its bytes into the ring, converting 8-bit samples to signed.
 * Returns the number of samples taken from the source. */
static s32 decode_pcm(LibMovieAudioSource *source, LibMovieAudioRing *ring, s32 samples)
{
    const u8 *data = source->data;
    u32 remaining = (u32)samples;
    u32 total;
    u32 ring_pos;
    u32 sample_bytes;
    u32 chunk;
    u8 *left;
    u8 *right;

    if (data != NULL) {
        if ((s32)remaining > source->bytes_left) {
            remaining = (u32)source->bytes_left;
        }
        source->bytes_left -= (s32)remaining;
    }
    total = remaining;
    if (total == 0) {
        return 0;
    }

    ring_pos = (u32)Shc_ModS32(ring->capacity, ring->written);
    sample_bytes = (source->bits == 8) ? 1u : 2u;
    left = ring->left + ring_pos * sample_bytes;
    right = ring->right;
    if (ring->channels == 2) {
        right += ring_pos * sample_bytes;
    }

    for (;;) {
        /* Fill up to the end of the ring, then wrap to its start. */
        if ((s32)(remaining + ring_pos) > ring->capacity) {
            chunk = (u32)ring->capacity - ring_pos;
        } else {
            chunk = remaining;
        }
        remaining -= chunk;
        if (sample_bytes == 1) {
            data = decode_8bit(left, right, data, chunk, source->channels);
        } else {
            data = decode_16bit(left, right, data, chunk, source->channels);
        }
        left = ring->left;
        right = ring->right;
        ring_pos = 0;
        if ((s32)remaining <= 0) {
            break;
        }
    }

    ring->written = (s32)((u32)ring->written + total);
    source->data = data;
    return (s32)total;
}

/* Decodes up to samples samples from source into the ring. PCM is copied by decode_pcm; other formats are
 * decoded by the codec routines, one ring segment at a time. Returns the number of samples written. */
s32 Lib_MovieAudioDecode(LibMovieAudioSource *source, LibMovieAudioRing *ring, s32 samples)
{
    u8 *left;
    u8 *right;
    u32 remaining;
    u32 decoded = 0;
    u32 ring_pos;
    u32 chunk;
    u32 produced;

    if (source->data != NULL && source->unknown_08 == 0) {
        return 0;
    }
    if (source->format == LIB_MOVIE_AUDIO_PCM || source->data == NULL) {
        return decode_pcm(source, ring, samples);
    }

    left = ring->left;
    right = ring->right;
    ring_pos = (u32)Shc_ModS32(ring->capacity, ring->written);
    left += ring_pos * 2u;
    right += ring_pos * 2u;
    remaining = (u32)samples;

    for (;;) {
        if ((s32)(remaining + ring_pos) > ring->capacity) {
            chunk = (u32)ring->capacity - ring_pos;
        } else {
            chunk = remaining;
        }
        remaining -= chunk;
        if (source->bits == LIB_MOVIE_AUDIO_CODEC_BITS) {
            produced = (u32)fn_8c09784c((u32)(uintptr_t)source, (s32)(uintptr_t)left,
                                        (s32)(uintptr_t)right, (s32)chunk);
        } else {
            if (ring->channels != 2) {
                right = NULL;
            }
            produced = fn_8c097988((u32)(uintptr_t)source, (u32)(uintptr_t)left,
                                   (u32)(uintptr_t)right, chunk);
        }
        left = ring->left;
        right = ring->right;
        decoded += produced;
        ring_pos = 0;
        if ((s32)remaining <= 0) {
            break;
        }
        if (produced != chunk) {
            break;
        }
    }

    ring->written = (s32)((u32)ring->written + decoded);
    return (s32)decoded;
}
