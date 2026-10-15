#include "game.h"

/* Boot sequence: sets up the system, display, sound, input and world, then runs the main loop. */
void Game_Main(void)
{
    u8 *screenshot_end;
    char *error_text;
    s32 volume;
    s32 result;

    screenshot_end = (u8 *)&g_screenshotFindFree + 4;
    g_displayConfig = (DisplayConfig *)screenshot_end;
    error_text = (char *)&g_errorStream + 0x103;
    Shc_StrCpyUnaligned(error_text, g_strBanner, (u32)(uintptr_t)screenshot_end);
    Sys_Init(g_strInterpreteur);

    g_quitConfirmFn = (QuitConfirmFn)Game_Shutdown;
    Launcher_Init();
    if (Display_Init() == 0) {
        App_Exit(0);
    }

    g_mouseCursorOn = 0;
    sh4_set_r(14, sh4_r(14));
    Splash_Show();

    g_gfxResetFn(0xff000000u);
    ScreenMargins_SetDefaults();
    Input_InitPlayers();
    Save_Init();
    result = World_InitAll();
    g_memAllocated = (u32)result;
    if (result == 0) {
        App_Exit(0);
    }

    Sound_InitDriver();
    Cdda_Init();
    if (g_optStereo == 0) {
        volume = sh4_ftrc((f32)g_optMusicVolume);
    } else {
        volume = g_optMusicVolume;
    }
    Cdda_SetVolume(volume);

    Materials_InitOverrides();
    Hud_InitHeaders();
    Fog_BuildTables();
    Frame_SetVblankCallback((KmCallbackFunc)Debug_SetBorderColorForState);
    Mem_Zero(g_rumblePorts, sizeof(g_rumblePorts));
    Rumble_DetectPorts();

    g_rumbleDelay = 0x64;
    sh4_set_r(14, sh4_r(14));
    result = Menu_InitWorld();
    if (result == 0) {
        App_Exit(0);
    }

    Clock_Update();
    g_mainLoopFn((AppFrameFn)Game_RunFrame);
    App_Exit(0);
}
