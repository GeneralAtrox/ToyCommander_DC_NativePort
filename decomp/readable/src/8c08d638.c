#include "game.h"

/* Runs one movie player command and returns the new LIB_MOVIE_STATE_*, or a negative error. Commands other than
 * STEP act on the player directly. STEP first moves a paused, opened or started player on, then decodes and draws
 * frames as the audio clock allows (catching up, skipping, or ending the movie). */
s32 Lib_MovieCommand(LibMoviePlayer *player, s32 command)
{
    u32 t;
    s32 state;
    s32 result;
    s32 decode_result = 0;
    s32 clock_frame;
    s32 audio_frame;
    s32 scan_frame;
    u32 frame_flags;
    u32 reader_state;
    void *stream_handle;

    t = 0;
    if (command != LIB_MOVIE_CMD_STEP) {
        state = player->state;
        t = (state == LIB_MOVIE_STATE_IDLE || state == LIB_MOVIE_STATE_RESTART);
        if (t) {
            sh4_set_t(t);
            player->position = Sdk_MovieStreamSeek(player->video_stream, -1);
            player->audio_stop(player);
        }
    }

    if (command == LIB_MOVIE_CMD_STEP) {
        state = player->state;
        t = ((u32)(state - LIB_MOVIE_STATE_IDLE) >= 14u);
        if (t) {
            player->state = -1982;
            sh4_set_t(t);
            return -1982;
        }

        t = 0;
        switch (state) {
        case LIB_MOVIE_STATE_IDLE:
            break;
        case LIB_MOVIE_STATE_PAUSED:
            sh4_set_t(t);
            player->get_time(player);
            result = player->audio_start(player);
            t = (result == -1983);
            if (t) {
                player->state = LIB_MOVIE_STATE_PAUSED;
                sh4_set_t(t);
                return LIB_MOVIE_STATE_PAUSED;
            }
            player->state = LIB_MOVIE_STATE_IDLE;
            break;
        case 2004:
        case 2005:
        case 2007:
        case LIB_MOVIE_STATE_2008:
        case 2009:
            sh4_set_t(t);
            result = Lib_MovieResumeAudio(player);
            t = (result >= 0);
            if (!t) {
                player->state = -1982;
                sh4_set_t(t);
                return -1982;
            }
            sh4_set_t(t);
            player->get_time(player);
            player->audio_start(player);
            t = sh4_t();
            player->state = LIB_MOVIE_STATE_IDLE;
            break;
        case LIB_MOVIE_STATE_STARTED:
        case LIB_MOVIE_STATE_OPENED:
            if (state == LIB_MOVIE_STATE_STARTED) {
                sh4_set_t(t);
                result = Lib_MovieOpen(player);
                t = (result >= 0);
                if (!t) {
                    sh4_set_t(t);
                    return result;
                }
            }
            sh4_set_t(t);
            player->audio_start(player);
            t = sh4_t();
            player->state = LIB_MOVIE_STATE_IDLE;
            player->frame = 0;
            break;
        case LIB_MOVIE_STATE_DONE:
            sh4_set_t(t);
            return LIB_MOVIE_STATE_DONE;
        default:
            player->state = -1982;
            sh4_set_t(t);
            return -1982;
        }
    } else {
        t = (command == LIB_MOVIE_CMD_START);
        if (t) {
            sh4_set_t(t);
            return Lib_MovieStart(player);
        }
        t = (command == LIB_MOVIE_CMD_CLOSE);
        if (t) {
            sh4_set_t(t);
            return Lib_MovieClose(player);
        }
        t = (command == LIB_MOVIE_CMD_STOP);
        if (t) {
            sh4_set_t(t);
            return Lib_MovieStop(player);
        }
        t = (command == LIB_MOVIE_CMD_PAUSE);
        if (t) {
            player->state = LIB_MOVIE_STATE_PAUSED;
            sh4_set_t(t);
            return LIB_MOVIE_STATE_PAUSED;
        }
    }

    /* The frame loop: repeats while the audio clock is at least max_lag frames ahead of the video. */
    do {
        sh4_set_t(t);
        reader_state = Sdk_MovieReaderGetState(player->reader);
        t = (reader_state == 6);
        if (!t) {
            sh4_set_t(t);
            reader_state = Sdk_MovieReaderGetState(player->reader);
            t = (reader_state == 7);
        }
        if (t) {
            sh4_set_t(t);
            stream_handle = Sdk_MovieStreamGetHandle(player->video_stream);
            t = (Lib_MovieDrainStream(stream_handle, 0) == 0);
            if (!t) {
                sh4_set_t(t);
                result = Sdk_MovieReaderService(player->reader, player->read_mode, -2);
                t = (result >= 0);
                if (!t) {
                    sh4_set_t(t);
                    return -1992;
                }
            }
        }

        sh4_set_t(t);
        clock_frame = player->get_time(player);
        t = (player->frame > clock_frame);
        if (t) {
            sh4_set_t(t);
            return 0;
        }

        sh4_set_t(t);
        player->audio_update(player, player->audio_feed_bytes);

        sh4_set_t(t);
        reader_state = Sdk_MovieReaderGetState(player->reader);
        t = (reader_state == 0);
        if (!t) {
            sh4_set_t(t);
            reader_state = Sdk_MovieReaderGetState(player->reader);
            t = (reader_state == 5);
        }
        if (t) {
            sh4_set_t(t);
            result = Sdk_MovieReaderService(player->reader, player->read_mode, -2);
            t = (result >= 0);
            if (!t) {
                sh4_set_t(t);
                return -1992;
            }
        }

        if (player->video_chunk < 0) {
            sh4_set_t(t);
            player->video_chunk = Sdk_MovieStreamGetChunk(player->video_stream, &player->video_chunk_data,
                                                          &player->video_chunk_size, 1, 1);
            t = (player->video_chunk == -1);
            if (t) {
                sh4_set_t(t);
                return Lib_MovieAtEnd(player);
            }
        }
        if (player->video_chunk < 0) {
            continue;
        }

        sh4_set_t(t);
        audio_frame = player->get_time(player);
        g_movieFrameLag = (s32)((u32)audio_frame - (u32)player->frame);

        if ((player->clock_flags & LIB_MOVIE_CLOCK_FREE) == 0) {
            if ((u32)g_movieFrameLag > ((u32)player->fps << 1)) {
                sh4_set_t(t);
                result = Lib_MovieAtEnd(player);
                t = (result == LIB_MOVIE_STATE_IDLE);
                if (t) {
                    sh4_set_t(t);
                    return result;
                }
                sh4_set_t(t);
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
            sh4_set_t(t);
            Sdk_MovieReaderReleaseChunk(player->reader, player->video_chunk);
        }

        t = (decode_result >= 0);
        if (!t) {
            sh4_set_t(t);
            return decode_result;
        }

        player->video_chunk = -3;
        player->frame++;
        if (player->frame_limit > player->position) {
            if ((s32)((u32)player->frame_limit - (u32)player->position) < player->frame) {
                t = 0;
                sh4_set_t(t);
                return Lib_MovieAtEnd(player);
            }
        }
    } while ((u32)g_movieFrameLag >= (u32)player->max_lag && (player->clock_flags & LIB_MOVIE_CLOCK_FREE) == 0);

    t = 0;
    sh4_set_t(t);
    return LIB_MOVIE_STATE_IDLE;
}
