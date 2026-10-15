#include "game.h"

/* Handles a drive error: for a tray-open or no-disc error, runs the tray hook once
   (not re-entrantly) and exits the game if the hook asks for it. */
void Fs_OnError(void *obj, s32 err)
{
    FsTrayHookFn trayHook;
    s32 hookResult;

    (void)obj;

    if (err != FS_ERR_TRAY_OPEN && err != FS_ERR_NO_DISC) {
        return;
    }
    trayHook = g_fsTrayHook;
    if (trayHook == 0) {
        return;
    }
    if (g_fsErrorBusy != 0) {
        return;
    }

    g_fsErrorBusy = 1;
    hookResult = trayHook();
    if (hookResult == 1) {
        g_exitRequest |= 2;
        App_Exit(0);
    }
    g_fsErrorBusy = 0;
}
