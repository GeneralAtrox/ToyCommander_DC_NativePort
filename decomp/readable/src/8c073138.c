#include "game.h"

/* Returns the negated bit index of the lowest set bit of mask (a negative shift count for shad).
 * Returns 0 when bit 0 is already set. */
s32 Lib_MaskLowBitShift(u32 mask)
{
    s32 shift = 0;

    while ((mask & 1u) == 0u) {
        mask >>= 1;
        shift--;
    }
    return shift;
}
