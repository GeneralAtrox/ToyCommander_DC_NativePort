#include "game.h"

/* Releases a movie decode handle: clears the top (in-use) bit of its flags word and zeroes its buffer word. */
void Sdk_MovieDecodeRelease(void *handle)
{
    u8 *decoder = (u8 *)handle;

    if (decoder == 0) {
        return;
    }
    *(u32 *)(decoder + 0x38) &= 0x7fffffffu;
    *(u32 *)(decoder + 0x4) = 0;
}
