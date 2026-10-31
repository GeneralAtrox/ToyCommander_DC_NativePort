#include "game.h"

/* Fills the table of powers of the base count byte (0x5d) at 0x10b8 (count^1..count^4) and their halves at
 * 0x10d8, then decrements the count. */
void Lib_FillPowerTable(s32 state_val)
{
    s32 param_1 = state_val;
    u8 *object = (u8 *)(uintptr_t)(u32)param_1;
    u8 *count = object + 0x5d;
    s32 *powers = (s32 *)(object + 0x10b8);
    s32 *halves = (s32 *)(object + 0x10d8);
    s32 i;

    for (i = 0; i < 4; i++) {
        u32 previous = (i > 0) ? (u32)powers[i - 1] : 1u;

        powers[i] = (s32)(*count * previous);
        halves[i] = powers[i] / 2;
    }
    *count = (u8)(*count - 1);
}
