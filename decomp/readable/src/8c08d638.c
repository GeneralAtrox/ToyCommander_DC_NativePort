#include "game.h"

/* Runs one movie player command and returns the new LIB_MOVIE_STATE_*, or a negative error. Commands other than
 * STEP act on the player directly. STEP first moves a paused, opened or started player on, then decodes and draws
 * frames as the audio clock allows (catching up, skipping, or ending the movie). */
s32 Lib_MovieCommand(LibMoviePlayer *player, s32 command)
{
    s32 state;
    s32 result;
    s32 decode_result = 0;
    s32 clock_frame;
    s32 audio_frame;
    s32 scan_frame;
    u32 frame_flags;
    void *stream_handle;

    if (command != LIB_MOVIE_CMD_STEP) {
        if (player->state == LIB_MOVIE_STATE_IDLE || player->state == LIB_MOVIE_STATE_RESTART) {
            player->position = Sdk_MovieStreamSeek(player->video_stream, -1);
            player->audio_stop(player);
        }
    }

    if (command == LIB_MOVIE_CMD_START) {
        return Lib_MovieStart(player);
    }
    if (command == LIB_MOVIE_CMD_CLOSE) {
        return Lib_MovieClose(player);
    }
    if (command == LIB_MOVIE_CMD_STOP) {
        return Lib_MovieStop(player);
    }
    if (command == LIB_MOVIE_CMD_PAUSE) {
        player->state = LIB_MOVIE_STATE_PAUSED;
        return LIB_MOVIE_STATE_PAUSED;
    }

    if (command == LIB_MOVIE_CMD_STEP) {
        state = player->state;
        if (state == LIB_MOVIE_STATE_PAUSED) {
            player->get_time(player);
            if (player->audio_start(player) == -1983) {
                player->state = LIB_MOVIE_STATE_PAUSED;
                return LIB_MOVIE_STATE_PAUSED;
            }
            player->state = LIB_MOVIE_STATE_IDLE;
        } else if (state == 2004 || state == 2005 || state == 2007 || state == LIB_MOVIE_STATE_2008 ||
                   state == 2009) {
            if (Lib_MovieResumeAudio(player) < 0) {
                player->state = -1982;
                return -1982;
            }
            player->get_time(player);
            player->audio_start(player);
            player->state = LIB_MOVIE_STATE_IDLE;
        } else if (state == LIB_MOVIE_STATE_STARTED || state == LIB_MOVIE_STATE_OPENED) {
            if (state == LIB_MOVIE_STATE_STARTED) {
                result = Lib_MovieOpen(player);
                if (result < 0) {
                    return result;
                }
            }
            player->audio_start(player);
            player->state = LIB_MOVIE_STATE_IDLE;
            player->frame = 0;
        } else if (state == LIB_MOVIE_STATE_DONE) {
            return LIB_MOVIE_STATE_DONE;
        } else if (state != LIB_MOVIE_STATE_IDLE) {
            player->state = -1982;
            return -1982;
        }
    }

    /* The frame loop: repeats while the audio clock is at least max_lag frames ahead of the video. */
    do {
        if (Sdk_MovieReaderGetState(player->reader) == 6 || Sdk_MovieReaderGetState(player->reader) == 7) {
            stream_handle = Sdk_MovieStreamGetHandle(player->video_stream);
            if (Lib_MovieDrainStream(stream_handle, 0) != 0) {
                if (Sdk_MovieReaderService(player->reader, player->read_mode, -2) < 0) {
                    return -1992;
                }
            }
        }

        clock_frame = player->get_time(player);
        if (player->frame > clock_frame) {
            return 0;
        }
        player->audio_update(player, player->audio_feed_bytes);

        if (Sdk_MovieReaderGetState(player->reader) == 0 || Sdk_MovieReaderGetState(player->reader) == 5) {
            if (Sdk_MovieReaderService(player->reader, player->read_mode, -2) < 0) {
                return -1992;
            }
        }

        if (player->video_chunk < 0) {
            player->video_chunk = Sdk_MovieStreamGetChunk(player->video_stream, &player->video_chunk_data,
                                                          &player->video_chunk_size, 1, 1);
            if (player->video_chunk == -1) {
                return Lib_MovieAtEnd(player);
            }
        }
        if (player->video_chunk < 0) {
            continue;
        }

        audio_frame = player->get_time(player);
        g_movieFrameLag = (s32)((u32)audio_frame - (u32)player->frame);

        if ((player->clock_flags & LIB_MOVIE_CLOCK_FREE) == 0) {
            if ((u32)g_movieFrameLag > ((u32)player->fps << 1)) {
                result = Lib_MovieAtEnd(player);
                if (result == LIB_MOVIE_STATE_IDLE) {
                    return result;
                }
                return -1981;
            }

            if ((u32)g_movieFrameLag >= (u32)player->max_lag ||
                (player->sync_flags & LIB_MOVIE_SYNC_CATCHING_UP) != 0) {
                scan_frame = audio_frame;
                if (g_movieFrameLag == 0) {
                    player->sync_flags = (u8)(player->sync_flags & ~LIB_MOVIE_SYNC_CATCHING_UP);
                } else {
                    player->sync_flags = (u8)(player->sync_flags | LIB_MOVIE_SYNC_CATCHING_UP);
                    /* Find the newest frame at or below the clock that the stream has flagged (bit 3),
                     * and skip to it. */
                    do {
                        frame_flags = Sdk_MovieStreamFrameFlags(player->video_stream, 0, scan_frame);
                        if ((s32)frame_flags < 0) {
                            break;
                        }
                        if ((frame_flags & 8) != 0) {
                            player->skip_to_frame = scan_frame;
                            break;
                        }
                        scan_frame = scan_frame - 1;
                        if (scan_frame < 0) {
                            break;
                        }
                    } while (scan_frame > player->frame);
                }
            }
        }

        if (player->frame >= player->skip_to_frame) {
            player->skip_to_frame = 0;
            player->sync_flags = (u8)(player->sync_flags & ~LIB_MOVIE_SYNC_SKIP_PENDING);
        }

        if (player->skip_to_frame == 0 && (u32)g_movieFrameLag < (u32)player->max_lag) {
            decode_result = Lib_MovieDecodeFrame(player, (player->sync_flags & LIB_MOVIE_SYNC_SKIP_PENDING) == 0 ? 1 : 0);
        } else {
            frame_flags = Sdk_MovieStreamFrameFlags(player->video_stream, 0, player->frame);
            if ((frame_flags & 8) != 0) {
                decode_result = Lib_MovieDecodeFrame(player, 1);
                player->sync_flags = (u8)(player->sync_flags & ~LIB_MOVIE_SYNC_SKIP_PENDING);
            } else if (player->skip_to_frame == 0) {
                decode_result = Lib_MovieDecodeFrame(player, 0);
            } else {
                player->sync_flags = (u8)(player->sync_flags | LIB_MOVIE_SYNC_SKIP_PENDING);
                player->frames_skipped++;
            }
        }

        if ((player->mode_flags & 0x10) == 0) {
            Sdk_MovieReaderReleaseChunk(player->reader, player->video_chunk);
        }
        if (decode_result < 0) {
            return decode_result;
        }

        player->video_chunk = -3;
        player->frame++;
        if (player->frame_limit > player->position) {
            if ((s32)((u32)player->frame_limit - (u32)player->position) < player->frame) {
                return Lib_MovieAtEnd(player);
            }
        }
    } while ((u32)g_movieFrameLag >= (u32)player->max_lag && (player->clock_flags & LIB_MOVIE_CLOCK_FREE) == 0);

    return LIB_MOVIE_STATE_IDLE;
}
