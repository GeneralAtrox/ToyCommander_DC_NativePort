#include "game.h"

/* Stops the movie's audio: clears the pending and block state, and resets the sound channels
 * when the movie has audio that was started. */
s32 Lib_MovieAudioStop(LibMoviePlayer *player)
{
    player->audio_pending = 0;
    player->audio_block = 0;

    if ((player->mode_flags & LIB_MOVIE_MODE_NO_AUDIO) != 0)
    {
        return 0;
    }
    if (player->audio_stream == NULL)
    {
        return 0;
    }

    SoundChan_Reset(player->channel[0]);
    SoundChan_Reset(player->channel[1]);
    return 0;
}
