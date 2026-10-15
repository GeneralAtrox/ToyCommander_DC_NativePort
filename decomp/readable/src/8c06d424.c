#include "game.h"

/* Advances the movie's sample count by the AICA read position moved since the last call. The read position
 * is 16 bits wide, so the delta is taken modulo 0x10000. */
void Lib_MovieAudioUpdatePos(LibMoviePlayer *player)
{
    u32 position;
    u32 delta;
    u32 port;

    port = (u32)player->channel[0];
    if (acDigiGetCurrentReadPosition(port, &position) == 0) {
        return;
    }

    delta = (position - player->last_read_pos) & 0xffffu;
    player->last_read_pos = position;
    player->samples_played += delta;
}
