#include "game.h"

/* The audio_open hook as this call passes it: three more words in r5..r7 (all 0 here). */
typedef s32 (*MovieAudioOpenFn)(LibMoviePlayer *player, u32 file, u32 position, u32 prefetch);

/* Seeks the movie to its start: position = start_frame (at least 0), then back from start_frame to the nearest
 * frame whose flags have bit 3 (a key frame), prefetch from there, create the video from the first chunk when the
 * player has none, and decode chunk by chunk (without output) up to position. Ends with the audio_open hook.
 * Returns 0 or a negative error: -1994 past the end, -1985 a failed read, -1991 the video's end, -1986 another
 * decode error, or the hook's own. */
s32 Lib_MovieSeekStart(LibMoviePlayer *player)
{
    s32 frame;
    u8 *info;
    u32 prefetch;
    s32 slot;
    s32 status;
    s32 rect_x;   /* Lib_VideoGetRect writes x and y here (both get the same slot) */
    LibVideo *video;

    frame = player->start_frame;
    player->position = frame;
    if (frame < 0) {
        player->position = 0;
    }

    info = (u8 *)Sdk_MovieStreamGetInfo(player->video_stream);
    if (player->position >= (s32)(*(u32 *)(info + 0x10) - 1u)) {
        return -1994;
    }

    while ((Sdk_MovieStreamFrameFlags(player->video_stream, 0, frame) & 8u) == 0u) {
        frame = frame - 1;
        if (frame < 0) {
            return -1994;
        }
    }

    prefetch = (u32)player->prefetch;
    if (player->prefetch < 0) {
        prefetch = (u32)((s32)(3u * player->buffer_bytes) / 4);
    }
    Sdk_MovieReaderPrefetch(player->reader, player->file, (u32)frame, prefetch);

    video = player->video;
    if (video == NULL) {
        if (Sdk_MovieReaderGetState(player->reader) == 6u || Sdk_MovieReaderGetState(player->reader) == 7u) {
            (void)Lib_MovieDrainStream(Sdk_MovieStreamGetHandle(player->video_stream), 1);
        }

        player->video_chunk = Sdk_MovieStreamGetChunk(player->video_stream, &player->video_chunk_data,
                                                      &player->video_chunk_size, 1, 1);
        video = Lib_VideoCreate(player->video_chunk_data);
        player->video = video;

        (void)Sdk_MovieStreamGetChunk(player->video_stream, NULL, NULL, 2, 0);

        (void)Lib_VideoGetRect(video, &rect_x, &rect_x, &player->video_width, &player->video_height);
    }

    while (frame < player->position) {
        slot = Sdk_MovieStreamGetChunk(player->video_stream, &player->video_chunk_data, &player->video_chunk_size,
                                       1, 1);
        player->video_chunk = slot;

        if (slot < 0) {
            if (slot == -1) {
                return -1994;
            }
            if (Sdk_MovieReaderService(player->reader, player->read_mode, -2) < 0) {
                return -1985;
            }
            continue;
        }

        frame = frame + 1;
        status = 0;
        if (Lib_VideoDecode(video, player->video_chunk_data) >= 0) {
            status = Lib_VideoOutputFrame(video, NULL);
        }
        Sdk_MovieReaderReleaseChunk(player->reader, slot);
        player->video_chunk = -1;
        if (status < 0) {
            return (status == -6) ? -1991 : -1986;
        }
    }

    status = ((MovieAudioOpenFn)player->audio_open)(player, 0u, 0u, 0u);
    if (status >= 0) {
        player->video_chunk = -1;
        return 0;
    }
    return status;
}
