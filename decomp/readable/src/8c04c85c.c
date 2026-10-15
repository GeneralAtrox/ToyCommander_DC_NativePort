#include "game.h"

/* Sets up the launcher kiosk mode when a manifest is present: enters the
 * manifest's directory, installs the menu, exit-poll and CDDA track hooks,
 * and selects the autorun mode when the manifest's second entry is "auto".
 * Returns the resulting launcher mode (0 when no manifest is present). */
s32 Launcher_Init(void)
{
    CddaState *cdda = &g_cdda;
    s32 count;
    const char *entry;

    g_launcherMode = 0;
    if (Lib_ManifestGetState() == 0) {
        return 0;
    }

    Lib_ReturnZero();
    Shc_StrCpyUnaligned(g_launcherDir, Lib_ManifestGetData(), (u32)(uintptr_t)Shc_StrCpyUnaligned);
    gdFsChangeDir(g_launcherDir);

    g_returnToMenuFn = System_ReturnToMenu;
    g_exitPollFn = (ExitPollFn)App_CheckLauncherExit;
    cdda->map_track = Lib_ManifestMapCddaTrack;
    g_launcherMode = 2;

    count = Lib_ManifestCount();
    if (count > 1) {
        entry = Lib_ManifestGetEntry(1);
        if (Str_CompareNoCase(entry, g_strAutoArg) == 0) {
            g_launcherMode = 1;
        }
    }

    return g_launcherMode;
}
