#include "game.h"

typedef s32 (*LibVideoDecodeHandler)(LibVideo *video, void *data);

/* Stores the data to decode in the video, clears flag bit 6 and passes the data on to the
 * video's decode handler (if any). Returns LIB_VIDEO_ERR_NULL / LIB_VIDEO_ERR_INVALID on a bad video. */
s32 Lib_VideoDecode(LibVideo *video, void *data)
{
    LibVideoDecodeHandler decode;

    if (video == NULL) {
        return LIB_VIDEO_ERR_NULL;
    }
    if ((video->flags & LIB_VIDEO_VALID) == 0) {
        return LIB_VIDEO_ERR_INVALID;
    }

    *(void **)((u8 *)video + 0x18) = data;
    video->flags &= 0xbf; /* clear bit 6 */

    if (data == NULL) {
        return 0;
    }
    decode = *(LibVideoDecodeHandler *)((u8 *)video + 0x30);
    if (decode == NULL) {
        return 0;
    }
    return decode(video, data);
}
