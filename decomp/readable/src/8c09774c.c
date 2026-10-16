#include "game.h"

/* Hooks that also receive a buffer in r5 (the original passes it; LibMovieHookFn does not declare it). */
typedef s32 (*MovieFrameHookFn)(LibMoviePlayer *player, void *buffer);

/* Decodes the player's current video chunk (-1988 on an error). A frame the player shows (draw, or a free-running
 * clock) runs frame_begin with the chunk, renders into the decode buffer, counts the frame drawn and runs draw_frame
 * with the buffer; frame_begin's nonzero result stops it. Otherwise the frame is rendered without output and counted
 * as skipped. Returns -1991 when the video reports its end (-6), else 0. */
s32 Lib_MovieDecodeFrame(LibMoviePlayer *player, s32 draw)
{
    void *chunk = player->video_chunk_data;
    void *output;
    s32 status;

    if (Lib_VideoDecode(player->video, chunk) < 0) {
        return -1988;
    }

    if ((player->clock_flags & LIB_MOVIE_CLOCK_FREE) == 0u && draw == 0) {
        (void)Lib_VideoOutputFrame(player->video, NULL);
        player->frames_skipped += 1;
        return 0;
    }

    status = ((MovieFrameHookFn)player->frame_begin)(player, chunk);
    if (status != 0) {
        return status;
    }

    output = player->decode_handle;
    status = Lib_VideoOutputFrame(player->video, output);
    player->frames_drawn += 1;
    (void)((MovieFrameHookFn)player->draw_frame)(player, output);

    if (status == -6) {
        return -1991;
    }
    return 0;
}
