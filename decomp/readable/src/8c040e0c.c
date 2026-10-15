#include "game.h"

/* Returns 1 once playback of the recorded demo has begun: the game is in
 * player-views mode and the playback cursor has moved past the demo header. */
s32 Demo_HasStarted(void)
{
    const DemoHeader *demo;
    const u8 *cursor;

    if (g_gameMode != GAME_MODE_PLAYER_VIEWS) {
        return 0;
    }

    demo = g_demoData;
    cursor = g_demoCursor;
    if (cursor <= (const u8 *)demo) {
        return 0;
    }

    return 1;
}
