#include "tc_rt.h"

u32 fn_8c09b254(u32 param_1, u32 param_2)
{
    u32 x = param_1;
    u32 n = param_2;
    u32 i = 0;
    u32 sp = 0x8cffe000u;
    u32 b0;
    u32 b1;
    u32 b21;
    u32 b31;
    u32 bit;
    u32 r;

    /* entry pushes: mov.l r14,@-r15; mov.l r13,@-r15; mov.l r12,@-r15 */
    wr32(sp - 4u, sh4_r(14));
    wr32(sp - 8u, sh4_r(13));
    wr32(sp - 12u, sh4_r(12));

    if (n != 0u) {
        do {
            b21 = (x & 0x00200000u) >> 21;
            b1 = (x & 0x00000002u) >> 1;
            b31 = x >> 31;
            b0 = x & 1u;
            bit = b1 ^ b21 ^ b31 ^ b0 ^ 1u;
            x = bit | (x << 1);
            i = i + 1u;
        } while (i < n);
    }

    /* byte swap of x */
    r = ((x << 24) & 0xff000000u) | ((x << 8) & 0x00ff0000u) |
        ((x >> 8) & 0x0000ff00u) | (x >> 24);
    return r;
}
