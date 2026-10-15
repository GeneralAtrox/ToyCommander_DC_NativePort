#include "game.h"

/* Returns 1 once demo playback has reached the end of the recorded frames (only in
 * player-views mode); the control preset is then re-applied. */
s32 Demo_IsFinished(void)
{
    const DemoHeader *demo;
    u32 demo_end;
    u32 cursor;

    if (g_gameMode != GAME_MODE_PLAYER_VIEWS) {
        return 0;
    }

    demo = g_demoData;
    demo_end = (u32)(uintptr_t)demo + demo->size;
    cursor = (u32)(uintptr_t)g_demoCursor;
    if (cursor < demo_end) {
        return 0;
    }

    Input_ApplyPresetAll(g_controlPreset);
    return 1;
}
