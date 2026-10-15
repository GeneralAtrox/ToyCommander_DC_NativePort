#include "game.h"

/* Closes the streams of a movie player in the original order (video, audio hook, audio stream, video stream,
 * file, reader). Each stream that is open is released by its own close function and its pointer is cleared. */
void Lib_MovieCloseStreams(LibMoviePlayer *player)
{
    if (player->video != NULL) {
        fn_8c06dd40((s32)(uintptr_t)player->video);
        player->video = NULL;
    }

    (void)player->audio_close(player);

    if (player->audio_stream != NULL) {
        fn_8c099298((u32)(uintptr_t)player->audio_stream);
        player->audio_stream = NULL;
    }

    if (player->video_stream != NULL) {
        fn_8c099298((u32)(uintptr_t)player->video_stream);
        player->video_stream = NULL;
    }

    if (player->file != NULL) {
        fn_8c099044((s32)(uintptr_t)player->file);
        player->file = NULL;
    }

    if (player->reader != NULL) {
        fn_8c0993d8((s32)(uintptr_t)player->reader);
        player->reader = NULL;
    }
}
