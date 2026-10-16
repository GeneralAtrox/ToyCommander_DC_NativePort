#include "game.h"

/* Opens the movie's reader, its file and the video and audio streams. Returns -1 when the reader or the file
 * cannot be opened; a failed file gives the reader back. */
s32 Lib_MovieOpenStreams(LibMoviePlayer *player)
{
    void *reader;
    void *file;

    player->video_chunk = -1;
    player->audio_chunk = -1;

    reader = Sdk_MovieReaderCreate(player->buffer_bytes, 0);
    player->reader = reader;
    if (reader == NULL) {
        return -1;
    }

    (void)Lib_MovieReaderSetParam(player->reader, player->value_214);

    file = Sdk_MovieFileOpen((const char *)player->path, reader);
    player->file = file;
    if (file == NULL) {
        Sdk_MovieReaderDestroy(reader);
        return -1;
    }

    player->video_stream = Sdk_MovieStreamOpen(file, 0, 1, 2);
    player->audio_stream = Sdk_MovieStreamOpen(file, 0, 1, 1);
    player->video = NULL;
    player->audio_source = NULL;
    return 0;
}
