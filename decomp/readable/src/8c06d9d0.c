#include "game.h"

/* Starts the movie's audio: when the movie has audio, clears the audio block state, runs an audio update,
 * starts the sound channel pair if there is an audio stream, then runs a second update at the audio rate. */
s32 Lib_MovieAudioStart(LibMoviePlayer *player)
{
    if ((player->mode_flags & LIB_MOVIE_MODE_NO_AUDIO) == 0) {
        player->audio_pending = 0;
        player->audio_block = 0;
        Lib_MovieAudioUpdate(player, LIB_MOVIE_AUDIO_FEED_BYTES);

        if ((player->mode_flags & LIB_MOVIE_MODE_NO_AUDIO) == 0) {
            if (player->audio_stream != NULL) {
                SoundChan_StartPair(player->channel[0], player->channel[1], 0);
            }
            Lib_MovieAudioUpdate(player, player->audio_rate);
        }
    }

    return 0;
}
