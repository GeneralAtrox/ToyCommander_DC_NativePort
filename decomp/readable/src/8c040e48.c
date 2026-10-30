#include "game.h"

/* Returns 1 once demo playback has reached the end of the recorded frames (only in
 * player-views mode); the control preset is then re-applied. */
s32 Demo_IsFinished(void)
{
    const DemoHeader *demo;
    u32 demo_end;
    u32 cursor;
    s32 preset;
    u32 saved_arg1;
    u32 saved_arg2;
    u32 saved_arg3;

    if (g_gameMode != GAME_MODE_PLAYER_VIEWS) {
        return 0;
    }

    demo = g_demoData;
    demo_end = (u32)(uintptr_t)demo + demo->size;
    cursor = (u32)(uintptr_t)g_demoCursor;
    if (cursor < demo_end) {
        return 0;
    }

    preset = g_controlPreset;
    sh4_set_r(4, (u32)preset);
    /* The call must leave the caller's r5..r7 as they were. */
    saved_arg1 = sh4_r(5);
    saved_arg2 = sh4_r(6);
    saved_arg3 = sh4_r(7);
    Input_ApplyPresetAll(preset);
    sh4_set_r(5, saved_arg1);
    sh4_set_r(6, saved_arg2);
    sh4_set_r(7, saved_arg3);
    return 1;
}
