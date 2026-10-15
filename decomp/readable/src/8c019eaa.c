#include "game.h"

/* Freezes the game clock for pause: records the pause start time, saves the clock, then silences sound and rumble. */
void Game_EnterPause(void)
{
    g_pauseTime = g_gameTime;
    Clock_Save();
    Sound_PauseAll();
    Rumble_StopAll();
}
