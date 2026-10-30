#include "game.h"

/* The argument registers r4..r7 are carried from call to call and handed back to the caller, so the calls
 * pass them on as four words. */
typedef void (*RegsProc)(u32 r4, u32 r5, u32 r6, u32 r7);
typedef s32 (*RegsFunc)(u32 r4, u32 r5, u32 r6, u32 r7);

static void Display_LoadArgRegs(const u32 *regs)
{
    sh4_set_r(4, regs[0]);
    sh4_set_r(5, regs[1]);
    sh4_set_r(6, regs[2]);
    sh4_set_r(7, regs[3]);
}

/* Clips drawing to the whole screen, one pixel short of the right and bottom edges. The clip callback also
 * takes the two edges as floats (fr6, fr7), as the original passes them. */
static void Display_SetFullScreenClip(u32 *regs)
{
    f32 maxX;
    f32 maxY;

    g_clipMinX = 0.0f;
    g_clipMinY = 0.0f;
    maxX = g_screenWidth - 1.0f;
    maxY = g_screenHeight - 1.0f;
    g_clipMaxX = maxX;
    g_clipMaxY = maxY;
    regs[0] = (u32)sh4_ftrc(g_clipMinX);
    regs[1] = (u32)sh4_ftrc(g_clipMinY);
    regs[2] = (u32)sh4_ftrc(g_clipMaxX);
    regs[3] = (u32)sh4_ftrc(g_clipMaxY);
    ((void (*)(s32, s32, s32, s32, f32, f32, f32, f32))g_clipRectFn)(
        (s32)regs[0], (s32)regs[1], (s32)regs[2], (s32)regs[3],
        g_clipMinX, g_clipMinY, g_clipMaxX, g_clipMaxY);
}

/* Calls a hook if it is set. The hook sees its own address in r12; the value r12 holds after it returns is
 * handed back (0 when the hook is not set). */
static u32 Display_CallIfSet(SdkProc fn, u32 *regs)
{
    if (fn == 0) {
        return 0;
    }
    sh4_set_r(12, (u32)(uintptr_t)fn);
    ((RegsProc)fn)(regs[0], regs[1], regs[2], regs[3]);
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
    u32 regs[4];

    /* r12 and r13 belong to the caller and are restored before returning. */
    callerR12 = sh4_r(12);
    callerR13 = sh4_r(13);
    regs[0] = (u32)width;
    regs[1] = (u32)height;
    regs[2] = (u32)bpp;
    regs[3] = sh4_r(7);

    if (((RegsFunc)Mesh_AllocVertexBuffers)(regs[0], regs[1], regs[2], regs[3]) != 0) {
        g_displayShutdownFn = Render_BeginFrame;
        if (g_renderMode == RENDER_MODE_PVR) {
            ((RegsProc)Lib_GfxInstallHooks)(regs[0], regs[1], regs[2], regs[3]);
        }

        setMode = g_displaySetModeFn;
        sh4_set_r(13, (u32)(uintptr_t)setMode);
        result = ((RegsFunc)setMode)((u32)width, (u32)height, (u32)bpp, regs[3]);
        if (result != 0) {
            sh4_set_r(13, (u32)result);
            Display_SetFullScreenClip(regs);
            Display_CallIfSet(g_displayModeHook1, regs);
            lastHook = Display_CallIfSet(g_displayModeHook2, regs);
            sh4_set_r(12, lastHook);
            ((RegsProc)g_displayModeDoneFn)(regs[0], regs[1], regs[2], regs[3]);
            Display_LoadArgRegs(regs);
            ((RegsProc)Fog_InitDefault)(regs[0], regs[1], regs[2], regs[3]);
            regs[3] += sh4_r(7);
        }

        sh4_set_r(13, (u32)result);
        Display_LoadArgRegs(regs);
        ((RegsProc)Display_SaveSettings)(regs[0], regs[1], regs[2], regs[3]);
        regs[2] += sh4_r(6);
    }

    sh4_set_r(12, callerR12);
    sh4_set_r(13, callerR13);
    sh4_set_r(4, regs[0]);
    sh4_set_r(5, regs[1]);
    sh4_set_r(6, regs[2]);
    sh4_set_r(7, regs[3]);
    return result;
}
