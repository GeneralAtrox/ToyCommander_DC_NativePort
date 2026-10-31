#include "game.h"

/* The rate word of an audio stream: its +0x04 block's +0x40 block's +0x88 word. */
static u32 MovieAudio_GetRate(void *audio_stream)
{
    u8 *audio_info = (u8 *)(uintptr_t)*(u32 *)((u8 *)audio_stream + 4);
    u8 *audio_body = (u8 *)(uintptr_t)*(u32 *)(audio_info + 0x40);

    return *(u32 *)(audio_body + 0x88);
}

/* Stores the video stream's frame count in *fps and the stream position in *pos (0 without audio). */
void Sdk_MovieGetStreamInfo(void *video_stream, void *audio_stream, s32 *fps, s32 *pos)
{
    s32 *fps_slot;
    u8 *video_info;
    u32 count;
    u32 rate;
    s32 frames;
    s32 scaled_frames;

    fps_slot = fps;
    video_info = (u8 *)(uintptr_t)*(u32 *)((u8 *)video_stream + 4);
    *fps = *(s32 *)(video_info + 8);

    if (audio_stream == NULL) {
        *pos = 0;
        return;
    }

    rate = MovieAudio_GetRate(audio_stream);
    if (rate == 0) {
        count = Lib_MovieAudioComputeCount(video_stream, audio_stream);
        frames = *fps_slot;
        scaled_frames = (s32)(3u * (u32)frames) / 4;
        *pos = (s32)(count * (u32)(scaled_frames + 1));
    } else {
        count = Lib_MovieAudioComputeCount(video_stream, audio_stream);
        rate = MovieAudio_GetRate(audio_stream);
        *pos = (s32)(count * rate);
    }
}
