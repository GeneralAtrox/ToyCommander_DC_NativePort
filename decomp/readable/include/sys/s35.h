/* S35: movie player setup (engine library). Lib_MovieInit clears a LibMoviePlayer (sdk_lib.h), points every
 * hook at a stub (Lib_MovieNopHook; get_time at Lib_MovieNopTime, audio_update at Lib_MovieNopUpdate), fills
 * the defaults below and calls the caller's two callbacks to install the real hooks. */
#ifndef S35_H
#define S35_H

/* Lib_MovieInit defaults. */
#define LIB_MOVIE_DEFAULT_WIDTH 640
#define LIB_MOVIE_DEFAULT_HEIGHT 480
#define LIB_MOVIE_DEFAULT_BUFFER_BYTES 0x200000u /* LibMoviePlayer.buffer_bytes */
#define LIB_MOVIE_DEFAULT_MAX_LAG 3              /* LibMoviePlayer.max_lag */
#define LIB_MOVIE_AUDIO_FEED_BYTES 0x1000        /* LibMoviePlayer.audio_feed_bytes */
#define LIB_MOVIE_PREFETCH_AUTO (-1)             /* LibMoviePlayer.prefetch: 3/4 of buffer_bytes */

/* LibMoviePlayer.sync_flags (+0xb8). */
#define LIB_MOVIE_SYNC_CATCHING_UP 0x80 /* behind the audio clock: frames are decoded without drawing */
#define LIB_MOVIE_SYNC_SKIP_PENDING 0x40

/* LibMoviePlayer.end_flags (+0xb9). */
#define LIB_MOVIE_END_STOP 0x4 /* stop at the end instead of looping */

/* LibMoviePlayer.mode_flags (+0xba). */
#define LIB_MOVIE_MODE_OPENED_EARLY 0x80
#define LIB_MOVIE_MODE_NO_AUDIO 0x40
#define LIB_MOVIE_MODE_LOOP 0x20

/* LibMoviePlayer.clock_flags (+0xbb). */
#define LIB_MOVIE_CLOCK_FREE 0x8 /* no audio sync: get_time returns LIB_MOVIE_TIME_FREE */
#define LIB_MOVIE_TIME_FREE 0x7fffffff

#endif
