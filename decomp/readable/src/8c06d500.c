#include "game.h"

/* Movie time from the audio: samples played times the rate, divided by fps. A free-running clock has no time. */
s32 Lib_MovieAudioGetTime(LibMoviePlayer *player)
{
    s32 audio_rate;
    s32 fps;
    s32 samples_played;
    s32 scaled_samples;

    if ((player->clock_flags & LIB_MOVIE_CLOCK_FREE) != 0) {
        return LIB_MOVIE_TIME_FREE;
    }

    Lib_MovieAudioUpdatePos(player);

    fps = player->fps;
    samples_played = player->samples_played;
    audio_rate = player->audio_rate;
    scaled_samples = (s32)((u32)samples_played * (u32)fps);

    return Shc_DivS32(audio_rate, scaled_samples);
}
