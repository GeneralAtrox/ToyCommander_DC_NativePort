#include "game.h"

/* The stream's audio header (word +4 of the stream); it holds a WAVE-style format block at +0x2c:
 * format tag (u16), channels (u16 at +0x2e), sample rate (+0x30), bytes per second (+0x34). */
static u8 *SndHeader(void *audio_stream)
{
    return *(u8 **)((u8 *)audio_stream + 4);
}

/* Reports the movie audio format (channels, rate, bytes per second, format tag) and returns the address of the
 * format block; with no stream, reports mono 22050 Hz PCM and returns 0. */
s32 Sdk_MovieSndDecoderOpen(void *audio_stream, s32 *channels, s32 *rate, s32 *frame_bytes, s32 *format)
{
    s32 tag;

    if (audio_stream == 0) {
        *channels = 1;
        *rate = 22050;
        *frame_bytes = 22050;
        *format = 1;
        return 0;
    }

    *channels = *(u16 *)(SndHeader(audio_stream) + 0x2e);
    *rate = *(s32 *)(SndHeader(audio_stream) + 0x30);
    tag = *(u16 *)(SndHeader(audio_stream) + 0x2c);
    *format = tag;

    if (tag == 1) {
        *frame_bytes = *(s32 *)(SndHeader(audio_stream) + 0x34);
    } else {
        /* 16-bit samples */
        *frame_bytes = (s32)(((u32)*rate * (u32)*channels) << 1);
    }

    return (s32)(uintptr_t)(SndHeader(audio_stream) + 0x2c);
}
