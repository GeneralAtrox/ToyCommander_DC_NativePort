#include "game.h"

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
    quit = confirm();
    if (quit == 0) {
        g_quitConfirmBusy = 0;
    }
    return quit;
}
