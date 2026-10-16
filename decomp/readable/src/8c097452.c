#include "game.h"

/* Closes the streams of a movie player in the original order (video, audio hook, audio stream, video stream,
 * file, reader). Each stream that is open is released by its own close function and its pointer is cleared. */
void Lib_MovieCloseStreams(LibMoviePlayer *player)
{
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

    if (player->reader != NULL) {
        Sdk_MovieReaderDestroy(player->reader);
        player->reader = NULL;
    }
}
