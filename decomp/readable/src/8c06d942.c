#include "game.h"

/* Releases what a movie player holds: its audio stream, its audio source and the two sound channels with their
 * sound RAM buffers. Each owned resource is cleared after it is released. */
s32 Lib_MovieAudioClose(LibMoviePlayer *player)
{
    if (player->audio_stream != NULL) {
        Lib_MovieAudioStop(player);
    }

    if (player->audio_source != NULL) {
        Sdk_MovieSndSourceFree((void *)(uintptr_t)((s32)(u32)(uintptr_t)player->audio_source));
        player->audio_source = NULL;
    }

    if (player->sound_ram_left != 0) {
        SoundChan_Clear(player->channel[0]);
        amHeapFree((void *)(uintptr_t)player->sound_ram_left);
        player->sound_ram_left = 0;
    }

    if (player->sound_ram_right != 0) {
        SoundChan_Clear(player->channel[1]);
        player->sound_ram_right = 0;
    }

    return 0;
}
