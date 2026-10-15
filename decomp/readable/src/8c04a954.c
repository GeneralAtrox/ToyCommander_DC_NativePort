#include "game.h"

/* Resets the wanted state of all AICA sound channels, then copies it to the applied table.
 * The sizes are the guest SoundChannel size (0x24 bytes), not the host sizeof. */
void SoundChan_InitTables(void)
{
    u32 chan;

    Sound_ApplyStereo();
    for (chan = 0; chan < SOUND_CHANNEL_COUNT; chan++) {
        Mem_Zero(&g_soundChannels[chan], 0x24u);
    }
    Mem_Copy(g_soundChansApplied, g_soundChannels, SOUND_CHANNEL_COUNT * 0x24u);
}
