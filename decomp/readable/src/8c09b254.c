#include "game.h"

/* Steps a 32-bit XNOR shift register (taps at bits 0, 1, 21 and 31) `steps` times
 * and returns the resulting state byte-swapped. */
u32 fn_8c09b254(u32 param_1, u32 param_2)
{
    u32 state = param_1;
    u32 steps = param_2;
    u32 i;

    for (i = 0; i < steps; i++) {
        u32 feedback = ((state >> 1) & 1u) ^ ((state >> 21) & 1u) ^ (state >> 31) ^ (state & 1u) ^ 1u;
        state = (state << 1) | feedback;
    }

    return (state << 24) | ((state << 8) & 0x00ff0000u) | ((state >> 8) & 0x0000ff00u) | (state >> 24);
}
