#include "game.h"

/* Opens the movie's reader, its file and the video and audio streams. Returns -1 when the reader or the file
 * cannot be opened; a failed file gives the reader back. */
s32 Lib_MovieOpenStreams(LibMoviePlayer *player)
{
    u32 reader;
    u32 file;

    player->video_chunk = -1;
    player->audio_chunk = -1;

    reader = (u32)fn_8c09932e(player->buffer_bytes, 0);
    player->reader = (void *)(uintptr_t)reader;
    if (reader == 0) {
        return -1;
    }

    (void)Lib_MovieReaderSetParam(player->reader, player->value_214);

    file = (u32)fn_8c099098((s32)reader, (u32)(uintptr_t)player->path);
    player->file = (void *)(uintptr_t)file;
    if (file == 0) {
        fn_8c0993d8((s32)reader);
        return -1;
    }

    player->video_stream = (void *)(uintptr_t)fn_8c09913c((s32)file, 0, 1, 2);
    player->audio_stream = (void *)(uintptr_t)fn_8c09913c((s32)file, 0, 1, 1);
    player->video = NULL;
    player->audio_source = NULL;
    return 0;
}
