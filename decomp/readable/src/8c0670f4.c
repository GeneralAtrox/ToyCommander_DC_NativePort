#include "game.h"

/* Clears the VMU LCD and drive tables, numbers the sockets and drives, then starts the memory card library.
 * Returns 1 when buInit succeeds. */
s32 Vmu_Init(void)
{
    s32 index;

    Mem_Zero(g_vmuLcds, 4 * sizeof(VmuLcd));
    for (index = 0; index < 4; index++) {
        g_vmuLcds[index].port_a = index * 6 + 1;
        g_vmuLcds[index].port_b = index * 6 + 2;
    }

    Mem_Zero(g_vmuDrives, sizeof(g_vmuDrives));
    for (index = 0; index < VMU_DRIVE_COUNT; index++) {
        g_vmuDrives[index].drive = index;
    }

    return (buInit(0xf, 0xff, g_buWork, Vmu_InstallCallbacks) == 0) ? 1 : 0;
}
