#include "game.h"

/* Quits the app: asks for confirmation unless forced, runs the display
   shutdown hook if one is registered, then shuts the system down. */
void App_Exit(s32 force)
{
    s32 confirmed;
    SdkProc displayShutdown;

    confirmed = App_ConfirmQuit();
    if (confirmed == 0 && force == 0) {
        return;
    }
    displayShutdown = g_displayShutdownFn;
    if (displayShutdown != 0) {
        ((void (*)(s32))displayShutdown)(force);
    }
    Sys_Shutdown(force);
}
