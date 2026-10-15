/* S36: movie player state machine (engine library). Lib_MoviePlay opens the player and runs Lib_MovieRunLoop:
 * each pass reads a command (Lib_MovieGetCommand: LIB_MOVIE_CMD_STOP once g_movieAborted is set, else the
 * pending command) and feeds it to Lib_MovieCommand, which returns the new LIB_MOVIE_STATE_* (sdk_lib.h) or a
 * negative error. The loop ends on DONE (1) or an error (-1); at RESTART it sends LIB_MOVIE_CMD_STOP. */
#ifndef S36_H
#define S36_H

/* Lib_MovieCommand commands (g_moviePendingCommand). */
#define LIB_MOVIE_CMD_STEP 0x0    /* decode / draw the next frame as the clock allows */
#define LIB_MOVIE_CMD_STOP 0x4
#define LIB_MOVIE_CMD_PAUSE 0x8
#define LIB_MOVIE_CMD_START 0x200
#define LIB_MOVIE_CMD_CLOSE 0x400

#define LIB_MOVIE_STATE_2008 2008 /* intermediate state between open and start */

/* Lib_MovieRunLoop results. */
#define LIB_MOVIE_RUN_DONE 1
#define LIB_MOVIE_RUN_ERROR (-1)

#define LIB_MOVIE_ERR_DECODER (-1997) /* Lib_MovieInitDecoder: the decoder could not start */

#endif
