#include "game.h"

/* The registry declares fn_8c08e608 void, but the original uses the count it returns in r0. */
typedef u32 (*StreamCountFn)(s32 param_r5, u32 param_r4);

/* Returns the video stream's frame rate in *fps and the current play position in *pos: the count
 * fn_8c08e608 returns, scaled by the audio stream's rate word (+0x88 of its format), or by 3/4 of the
 * frame rate plus one when that word is 0. No audio stream gives position 0. */
void Sdk_MovieGetStreamInfo(void *video_stream, void *audio_stream, s32 *fps, s32 *pos)
{
    StreamCountFn get_count = (StreamCountFn)fn_8c08e608;
    u8 *video_info;
    u8 *audio_info;
    u8 *audio_format;
    u32 count;
    s32 scale;

    video_info = *(u8 **)((u8 *)video_stream + 4);
    *fps = *(s32 *)(video_info + 8);

    if (audio_stream == 0) {
        *pos = 0;
        return;
    }

    audio_info = *(u8 **)((u8 *)audio_stream + 4);
    audio_format = *(u8 **)(audio_info + 0x40);
    if (*(u32 *)(audio_format + 0x88) == 0) {
        count = get_count((s32)(uintptr_t)audio_stream, (u32)(uintptr_t)video_stream);
        scale = *fps * 3 / 4 + 1;
        *pos = (s32)(count * (u32)scale);
        return;
    }

    count = get_count((s32)(uintptr_t)audio_stream, (u32)(uintptr_t)video_stream);
    /* the callee may have changed the stream, so the rate is read again */
    audio_info = *(u8 **)((u8 *)audio_stream + 4);
    audio_format = *(u8 **)(audio_info + 0x40);
    *pos = (s32)(count * *(u32 *)(audio_format + 0x88));
}
