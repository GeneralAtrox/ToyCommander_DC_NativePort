#include "game.h"

/* Allocates a pad slot for each Maple port (A..D). Each slot is identified by the address of its
 * entry in g_padPortIds. */
void Lib_PadAllocPorts(void)
{
    s32 i;

    for (i = 0; i < LIB_PAD_PORTS; i++) {
        (void)Pad_AllocSlot((u32)(uintptr_t)&g_padPortIds[i]);
    }
}
