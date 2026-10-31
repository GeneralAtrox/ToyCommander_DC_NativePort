#include "game.h"

/* Divides the stream's divisor word into the rate (the rate source's word 0x30, or 22050 without a rate source)
 * and returns the quotient. */
u32 Lib_MovieAudioComputeCount(void *stream, void *rate_source)
{
    u8 *stream_info;
    u8 *rate_info;
    s32 divisor;
    u32 rate;

    stream_info = (u8 *)(uintptr_t)*(u32 *)((u8 *)stream + 4);
    divisor = (s32)*(u32 *)(stream_info + 8);

    rate = 22050u;
    if (rate_source != 0) {
        rate_info = (u8 *)(uintptr_t)*(u32 *)((u8 *)rate_source + 4);
        rate = *(u32 *)(rate_info + 0x30);
    }

    return (u32)Shc_DivS32(divisor, (s32)rate);
}
