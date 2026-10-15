#include "game.h"

/* Runs the main loop: a non-null frame replaces the stored frame function, then
   frames run until App_ConfirmQuit reports that the player wants to quit. */
void App_MainLoop(AppFrameFn frame)
{
    s32 quit = 0;

    if (frame != 0) {
        g_mainLoopFrameFn = frame;
    }
    while (quit == 0) {
        while (App_RunFrame(g_mainLoopFrameFn) == 0) {
        }
        quit = App_ConfirmQuit();
    }
}
