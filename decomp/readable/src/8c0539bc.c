#include "game.h"

/* Clips drawing to the whole screen, one pixel short of the right and bottom edges. */
static void Display_SetFullScreenClip(void)
{
    ClipRectFn clipRect;

    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    g_clipMaxX = g_screenWidth - 1.0f;
    g_clipMaxY = g_screenHeight - 1.0f;
    clipRect = g_clipRectFn;
    clipRect(sh4_ftrc(g_clipMinX), sh4_ftrc(g_clipMinY), sh4_ftrc(g_clipMaxX), sh4_ftrc(g_clipMaxY));
}

static void Display_CallIfSet(SdkProc fn)
{
    if (fn != 0) {
        fn();
    }
}

/* Switches the display to width x height at bpp and returns the mode setter's result. On failure (no mesh
 * buffers, or the setter returns 0) only the settings are saved. */
s32 Display_SetMode(s32 width, s32 height, s32 bpp)
{
    DisplaySetModeFn setMode;
    s32 result;

    if (Mesh_AllocVertexBuffers() == 0) {
        return 0;
    }

    g_displayShutdownFn = Render_BeginFrame;
    if (g_renderMode == RENDER_MODE_PVR) {
        Lib_GfxInstallHooks();
    }

    setMode = g_displaySetModeFn;
    result = setMode(width, height, bpp);
    if (result != 0) {
        Display_SetFullScreenClip();
        Display_CallIfSet(g_displayModeHook1);
        Display_CallIfSet(g_displayModeHook2);
        g_displayModeDoneFn();
        Fog_InitDefault();
    }

    Display_SaveSettings();
    return result;
}
