#include "game.h"

/* Name of the pad in slot `index`: the name word of its device record, or the empty name when the slot has no
 * device. */
const char *Lib_PadGetName(s32 index)
{
    u32 portAddr;
    u32 device;

    portAddr = g_pads[index].port;
    device = fn_8c0b3784((s32)*(const u32 *)(uintptr_t)portAddr);
    if (device == 0) {
        return g_strPadNoName;
    }
    return (const char *)(uintptr_t)*(const u32 *)((const u8 *)(uintptr_t)device + 0x24);
}
