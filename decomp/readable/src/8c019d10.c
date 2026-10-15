#include "game.h"

/* The exit code of the game: 0 while it runs, -1 for the paused menu state, else 1..3 from the launcher mode,
 * the scene state and the GAME_FLAG_EXIT_CODE_* bits. */
s32 Game_GetExitCode(void)
{
    s32 launcher_mode = g_launcherMode;
    s32 game_mode = g_gameMode;
    u32 flags = g_gameFlags;
    s32 code = 0;

    if (launcher_mode == 1) {
        if (g_startPressed != 0) {
            code = 1;
        } else if (game_mode == 2) {
            if (Demo_IsFinished() != 0) {
                code = 1;
            }
        } else if ((flags & (GAME_FLAG_EXIT_CODE_2 | GAME_FLAG_EXIT_CODE_3 | GAME_FLAG_CHEAT_10)) != 0) {
            code = 1;
        }
    } else if (launcher_mode == 2) {
        if ((flags & GAME_FLAG_CHEAT_08) == 0) {
            code = -1;
        } else if ((flags & GAME_FLAG_EXIT_CODE_3) != 0) {
            code = 3;
        } else if ((flags & GAME_FLAG_EXIT_CODE_2) != 0) {
            code = 2;
        } else if ((flags & GAME_FLAG_CHEAT_10) != 0) {
            code = 1;
        }
    } else if (game_mode == 2) {
        if (g_startPressed != 0 || Demo_IsFinished() != 0) {
            Random_SeedFromRtc();
            code = 1;
        }
    } else if ((flags & GAME_FLAG_EXIT_CODE_3) != 0) {
        code = 3;
    } else if ((flags & GAME_FLAG_EXIT_CODE_2) != 0) {
        code = 2;
    } else if ((flags & GAME_FLAG_CHEAT_10) != 0) {
        code = 1;
    }

    return code;
}
