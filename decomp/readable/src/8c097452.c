#include "game.h"

/* Closes the streams of a movie player in the original order (video, audio hook, audio stream, video stream,
 * file, reader). Each stream that is open is released by its own close function and its pointer is cleared. */
void Lib_MovieCloseStreams(LibMoviePlayer *player)
{
    u32 t;

    if (player->video != NULL) {
        Lib_VideoDestroy(player->video);
        player->video = NULL;
    }

    (void)player->audio_close(player);

    if (player->audio_stream != NULL) {
        Sdk_MovieStreamClose(player->audio_stream);
        player->audio_stream = NULL;
    }

    if (player->video_stream != NULL) {
        Sdk_MovieStreamClose(player->video_stream);
        player->video_stream = NULL;
    }

    if (player->file != NULL) {
        Sdk_MovieFileClose(player->file);
        player->file = NULL;
    }

    /* T is set by the reader test: 1 when there is no reader. The reader destroy leaves its own T, which the
     * caller of this function reads. */
    t = player->reader == NULL;
    if (!t) {
        sh4_set_t(t);
        Sdk_MovieReaderDestroy(player->reader);
        t = sh4_t();
        player->reader = NULL;
    }
    sh4_set_t(t);
}
