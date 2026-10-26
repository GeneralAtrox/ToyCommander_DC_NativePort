#include "game.h"

/* Clips drawing to the whole screen, one pixel short of the right and bottom edges. The clip callback also
 * takes the two edges as floats (fr6, fr7), as the original passes them. */
static void Display_SetFullScreenClip(void)
{
    f32 maxX;
    f32 maxY;

    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    maxX = g_screenWidth - 1.0f;
    maxY = g_screenHeight - 1.0f;
    g_clipMaxX = maxX;
    g_clipMaxY = maxY;
    ((void (*)(s32, s32, s32, s32, f32, f32, f32, f32))g_clipRectFn)(
        sh4_ftrc(g_clipMinX), sh4_ftrc(g_clipMinY), sh4_ftrc(g_clipMaxX), sh4_ftrc(g_clipMaxY),
        g_clipMinX, g_clipMinY, g_clipMaxX, g_clipMaxY);
}

/* Calls a hook if it is set. The hook sees its own address in r12; the value r12 holds after it returns is
 * handed back (0 when the hook is not set). */
static u32 Display_CallIfSet(SdkProc fn)
{
    if (fn == 0) {
        return 0;
    }
    sh4_set_r(12, (u32)(uintptr_t)fn);
    fn();
    return sh4_r(12);
}

/* Switches the display to width x height at bpp and returns the mode setter's result. On failure (no mesh
 * buffers, or the setter returns 0) only the settings are saved. */
s32 Display_SetMode(s32 width, s32 height, s32 bpp)
{
    DisplaySetModeFn setMode;
    s32 result = 0;
    u32 lastHook;
    u32 callerR12;
    u32 callerR13;

    /* r12 and r13 belong to the caller and are restored before returning. */
    callerR12 = sh4_r(12);
    callerR13 = sh4_r(13);

    if (Mesh_AllocVertexBuffers() != 0) {
        g_displayShutdownFn = Render_BeginFrame;
        if (g_renderMode == RENDER_MODE_PVR) {
            Lib_GfxInstallHooks();
        }

        setMode = g_displaySetModeFn;
        sh4_set_r(13, (u32)(uintptr_t)setMode);
        result = setMode(width, height, bpp);
        if (result != 0) {
            sh4_set_r(13, (u32)result);
            Display_SetFullScreenClip();
            Display_CallIfSet(g_displayModeHook1);
            lastHook = Display_CallIfSet(g_displayModeHook2);
            sh4_set_r(12, lastHook);
            g_displayModeDoneFn();
            Fog_InitDefault();
        }

        sh4_set_r(13, (u32)result);
        Display_SaveSettings();
    }

    sh4_set_r(12, callerR12);
    sh4_set_r(13, callerR13);
    return result;
}
