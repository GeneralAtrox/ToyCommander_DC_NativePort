#include "game.h"

/* Installs the SDK's graphics hooks: display, frame callbacks, main loop and reset/read-pixel services. */
void Lib_GfxInstallHooks(void)
{
    g_clipRectFn = Lib_ClipRectNop;
    g_displaySetModeFn = Pvr_SetDisplayMode;
    g_renderBeginFn = Display_Shutdown;
    g_frameBeginFn = Pvr_BeginScene;
    g_frameEndFn = (FrameHookFn)Frame_End;
    g_frameIsOpenFn = Pvr_IsPassOpen;
    g_displayModeDoneFn = Display_ModeDoneNop;
    g_mainLoopFn = App_MainLoopEntry;
    g_runFrameFn = App_RunFrameEntry;
    g_gfxResetFn = Lib_GfxResetWithBgColor;
    g_screenReadPixelFn = Lib_ScreenReadPixel;
}
