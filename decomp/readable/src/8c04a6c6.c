#include "game.h"

/* Clears the sound channel's state (all 0x24 bytes of its SoundChannel record). */
void SoundChan_Clear(s32 chan)
{
    Mem_Zero(&g_soundChannels[chan], 0x24u);
}
