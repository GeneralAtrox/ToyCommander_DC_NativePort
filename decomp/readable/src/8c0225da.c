#include "game.h"

/* Cheat: sets the progress flag bit 0x4 of the last level group's word and the progress mask bit 0x100. */
void Cheat_SetProgressBits(void)
{
    g_progressFlags[7] = (u16)(g_progressFlags[7] | 0x4u);
    g_progressMask = (u16)(g_progressMask | 0x100u);
}
