#include "game.h"

/* Returns value with its trailing zero bits shifted out; 0 for an input of 0. */
u32 Lib_MaskNormalize(u32 mask)
{
    u32 value = mask;

    if (value == 0) {
        return 0;
    }
    while ((value & 1) == 0) {
        value >>= 1;
    }
    return value;
}
