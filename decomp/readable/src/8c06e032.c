#include "game.h"

/* The video's frame output handler (LibVideo + 0x34). */
typedef s32 (*LibVideoFrameFn)(LibVideo *video, void *output);

static LibVideoFrameFn *video_frame_fn(LibVideo *video)
{
    return (LibVideoFrameFn *)((u8 *)video + 0x34);
}

static u32 *output_word(void *output, u32 offset)
{
    return (u32 *)((u8 *)output + offset);
}

/* Outputs one frame of a video through its frame handler: fills three output words first when the video has
 * the +0x3c data, then calls the handler (when +0x18 is set) and 8c08e304 when the output's flag 0x40 is set. */
s32 Lib_VideoOutputFrame(LibVideo *video, void *output)
{
    s32 result;

    if (video == NULL) {
        return LIB_VIDEO_ERR_NULL;
    }
    if ((video->flags & LIB_VIDEO_VALID) == 0 || *video_frame_fn(video) == NULL) {
        return LIB_VIDEO_ERR_INVALID;
    }

    if (output != NULL && *(u32 *)((u8 *)video + 0x3c) != 0) {
        u32 videoAddr = (u32)(uintptr_t)video;
        u32 outputAddr = (u32)(uintptr_t)output;

        *output_word(output, 0x4c) = Lib_MovieLookupFrameLag((void *)(uintptr_t)((s32)videoAddr), outputAddr);
        *output_word(output, 0x54) = Lib_MovieLookupWord((void *)(uintptr_t)((s32)videoAddr), outputAddr);
        *output_word(output, 0x50) = Lib_MovieLookupEntry((void *)(uintptr_t)((s32)videoAddr), outputAddr);
        if (*output_word(output, 0x50) == 0xffffffffu) {
            return -6;
        }
    }

    if (*(u32 *)((u8 *)video + 0x18) == 0) {
        return 1;
    }

    result = (*video_frame_fn(video))(video, output);

    if (output != NULL && (*((u8 *)output + 0x67) & 0x40) != 0) {
        /* its first parameter goes in r5, the second in r4 */
        Lib_MovieFillOutputColumns((void *)video, (s32)(uintptr_t)output);
    }
    return result;
}
