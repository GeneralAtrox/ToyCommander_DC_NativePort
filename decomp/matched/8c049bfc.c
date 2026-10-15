#include "tc_rt.h"

/* Top byte of a word as the original's shift sequence computes it:
 * x >> 24 when x >= 0, and ~((~x) >> 24) when x < 0. */
static u32 top_byte(u32 x)
{
    if ((s32)x >= 0) {
        return x >> 24;
    }
    return ~((~x) >> 24);
}

s32 fn_8c049bfc(void)
{
    TcArgs args = { 0 };
    u32 base = 0x8cffde58u; /* r12: the stack array at r15 - 408 */
    u32 r13 = 2u;
    u32 r0;
    u32 v;
    u32 r3;

    do {
        args.r[0] = 1u;
        args.r[1] = base;
        r0 = tc_call(0x8c0b3188u, &args);
    } while (r0 == 0xfffffff3u);

    r0 = rd32(base + 8u);
    v = top_byte(r0);
    while (v != 1u) {
        r13 = r13 + 1u;
        r0 = rd32(base + (r13 << 2));
        v = top_byte(r0);
    }

    wr32(0x8c0d9048u, 4u);
    r0 = rd32(base + (r13 << 2));
    v = top_byte(r0);
    while (v == 1u) {
        r13 = r13 + 1u;
        r0 = rd32(base + (r13 << 2));
        v = top_byte(r0);
    }

    r3 = rd32(0x8c0d9048u);
    r13 = r13 - r3;
    wr32(0x8c0d904cu, r13);
    return (s32)r13;
}
