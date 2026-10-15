#include "game.h"

/* Returns value with its trailing zero bits shifted out; 0 for an input of 0. */
u32 fn_8c073150(u32 param_1)
{
    u32 value = param_1;

    if (value == 0) {
        return 0;
    }
    while ((value & 1) == 0) {
        value >>= 1;
    }
    return value;
}
