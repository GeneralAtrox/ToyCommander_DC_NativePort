#include "game.h"

/* In game mode 2, restarts the recorded demo: the playback cursor goes back to the first frame, the input preset is
 * reset and the demo value is cleared. */
void Demo_Rewind(void)
{
    const DemoHeader *demo;

    if (g_gameMode != 2) {
        return;
    }

    demo = g_demoData;
    g_demoCursor = (const u8 *)demo + sizeof(DemoHeader);
    Input_ApplyPresetAll(0);
    g_demoValue = 0;
}
