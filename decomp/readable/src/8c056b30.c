#include "game.h"

/* Maps a bit depth (15, 24 or 32) to the Kamui texture format; other depths use the default. */
s32 Display_BppToKmFormat(s32 bpp)
{
    if (bpp == 0xf) {
        return KM_FORMAT_BPP15;
    }
    if (bpp == 0x18) {
        return KM_FORMAT_BPP24;
    }
    if (bpp == 0x20) {
        return KM_FORMAT_BPP32;
    }
    return KM_FORMAT_DEFAULT;
}
