#include "game.h"

/* Shuts down the config, file system and hardware layers, masks interrupts, then runs the return-to-menu hook if set. */
s32 Sys_Shutdown(s32 unused_force)
{
    u32 status;
    SdkProc returnToMenu;

    (void)unused_force;
    Sy_CfgExit();
    Fs_Shutdown();
    syRtcFinish();
    pdExitPeripheral();
    syMallocFinish();
    syHwFinish();

    /* raise the interrupt mask to 15 */
    status = (sh4_stc_sr() & 0xfffffcfcu) | sh4_t();
    status &= 0xffffff0fu;
    status |= 0xf0u;
    sh4_ldc_sr(status);

    returnToMenu = g_returnToMenuFn;
    if (returnToMenu != 0) {
        return ((s32 (*)(void))returnToMenu)();
    }
    return (s32)status;
}
