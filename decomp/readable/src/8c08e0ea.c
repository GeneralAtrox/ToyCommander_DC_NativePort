#include "game.h"

/* Hands a new buffer of sound data to an open movie sound source; for PCM data (format tag 1 in the
 * WAVEFORMATEX-like header at 0x40) it also stores the number of sample frames in the buffer. */
void Sdk_MovieSndSourceFeed(void *source, void *data, u32 size)
{
    u8 *src = (u8 *)source;
    u32 channels;
    u32 bytes_per_sample;

    if (src == NULL) {
        return;
    }
    if (*(u32 *)(src + 0x18) == 0) {          /* not open */
        return;
    }
    *(u32 *)(src + 0x00) = (u32)(uintptr_t)data;
    *(u32 *)(src + 0x08) = size;
    *(u32 *)(src + 0x2c) = 1;                  /* data fed */
    *(u32 *)(src + 0x04) = 0;                  /* read position */
    *(u32 *)(src + 0x30) = 0;
    if (*(u16 *)(src + 0x40) != 1) {           /* format tag: PCM */
        return;
    }
    channels = *(u16 *)(src + 0x42);
    bytes_per_sample = (u32)(*(u16 *)(src + 0x4e) >> 3);
    *(s32 *)(src + 0x20) = Shc_DivS32((s32)(channels * bytes_per_sample), (s32)size);
}
