#include "game.h"

/* Leaves the pause state: restores the game clock first, then resumes sound. */
void Game_LeavePause(void)
{
    Clock_Restore();
    Sound_ResumeAll();
}
