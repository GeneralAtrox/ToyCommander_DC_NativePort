#include "game.h"

/* Calls the confirm handler with the argument registers the original sets up:
 * r4..r7 = 1, 1, 0, 0 and fr4..fr11 = 0. */
static s32 CallQuitConfirm(QuitConfirmFn confirm)
{
    return ((s32 (*)(s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32))confirm)(
        1, 1, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

/* Asks the user whether to quit. Returns 1 when the app may proceed to quit
 * (no confirm handler installed, or a confirm is already in progress). Otherwise
 * runs the handler and clears the busy flag if it declined. */
s32 App_ConfirmQuit(void)
{
    QuitConfirmFn confirm = g_quitConfirmFn;
    s32 quit;

    if (confirm == 0) {
        return 1;
    }
    if (g_quitConfirmBusy != 0) {
        return 1;
    }

    g_quitConfirmBusy = 1;
    quit = CallQuitConfirm(confirm);
    if (quit == 0) {
        g_quitConfirmBusy = 0;
    }
    return quit;
}
