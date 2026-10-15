#include "game.h"

/* Resets the display shutdown hook, starts the texture pool, then runs the
   optional render-begin hook and the render-begin callback. */
void Render_BeginFrame(void)
{
    SdkProc hook;

    g_displayShutdownFn = 0;
    TexturePool_Begin();

    hook = g_renderBeginHook;
    if (hook != 0) {
        hook();
    }

    g_renderBeginFn();
}
