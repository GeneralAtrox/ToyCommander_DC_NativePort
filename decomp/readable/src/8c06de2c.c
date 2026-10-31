#include "game.h"

/* Status of a record from its flag byte at offset 7: -2 no record, -1 not active (bit 0x80 clear),
 * 1 active with bit 0x08 set, 0 active otherwise. */
s32 Lib_RecordGetStatus(void *record)
{
    s32 param_1 = (s32)(uintptr_t)record;
    const u8 *record_local = (const u8 *)(uintptr_t)(u32)param_1;
    u8 flags;

    if (record_local == NULL) {
        return -2;
    }
    flags = record_local[7];
    if ((flags & 0x80u) == 0) {
        return -1;
    }
    if ((flags & 0x8u) != 0) {
        return 1;
    }
    return 0;
}
