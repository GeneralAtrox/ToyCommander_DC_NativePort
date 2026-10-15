#include "game.h"

/* Launcher kiosk check: asks the game to quit after LAUNCHER_IDLE_TIME ms without input,
 * or when the launcher requests an exit. Returns LAUNCHER_EXIT_IDLE to quit, 0 to keep running. */
s32 App_CheckLauncherExit(void)
{
    u32 anyButton;
    s32 pollResult;

    if (g_launcherMode == 2) {
        anyButton = Lib_InputAnyButtonPressed(0xffffffffu);
        if (anyButton != 0 || g_launcherIdleDeadline == 0) {
            g_launcherIdleDeadline = g_gameTime + LAUNCHER_IDLE_TIME;
        } else if (g_gameTime > g_launcherIdleDeadline) {
            return LAUNCHER_EXIT_IDLE;
        }
    }

    pollResult = Lib_ManifestPollExit();
    if (pollResult == LIB_MANIFEST_EXIT_REQUESTED) {
        return LAUNCHER_EXIT_IDLE;
    }
    return 0;
}
