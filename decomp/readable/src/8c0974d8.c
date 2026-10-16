#include "game.h"

/* Restarts the movie's audio once the stream has read ahead far enough. Returns -1994 while the
 * current position is still on the last frame of the stream, else 0. */
s32 Lib_MovieResumeAudio(LibMoviePlayer *player)
{
    void *stream;
    s32 last_frame;
    u32 file;
    s32 position;
    s32 prefetch;

    if (player->position < 0) {
        player->position = 0;
    }

    stream = Sdk_MovieStreamGetInfo(player->video_stream);
    last_frame = *(s32 *)((u8 *)stream + 0x10) - 1;
    if (player->position >= last_frame) {
        return -1994;
    }

    prefetch = player->prefetch;
    file = (u32)(uintptr_t)player->file;
    position = player->position;
    Sdk_MovieReaderPrefetch(player->reader, player->file, (u32)position, (u32)prefetch);

    /* The audio hook also receives the file, position and prefetch in r5..r7. */
    ((s32 (*)(LibMoviePlayer *, u32, u32, u32))player->audio_open)(player, file, (u32)position,
                                                                   (u32)prefetch);
    return 0;
}
