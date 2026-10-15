#include "tc_rt.h"

/* One unrolled half of the loop body: fills the 0x214-byte record at base for index idx,
 * calls 0x8c01ad90 with the pointer just stored, and stores its r0 back at base+0x218. */
static void blk(u32 base, u32 idx)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 ret;

    wr32(base, 0u);
    wr32(base + 0x214u, idx);
    wr32(base + 0x220u, idx * 20u + 0x8c0a5548u);
    wr32(base + 0x210u, idx * 48u + 0x8c0fd7c8u);
    args.r[0] = rd32(base + 0x210u);
    ret = tc_call(0x8c01ad90u, &args);
    wr32(base + 0x218u, ret);
}

void fn_8c03ddf8(void)
{
    TcArgs args = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 base;
    u32 i;

    wr32(0x8c0d62b4u, 1u);
    wr32(0x8c0d62b4u + 4u, 0x000f06feu);
    wr32(0x8c0fd7b8u, 0x8c0d62b4u);
    args.r[0] = 0x8c0d62b4u;
    (void)tc_call(0x8c0669e4u, &args);

    base = 0x8c0d5904u;
    for (i = 0u; i < 4u; i += 2u) {
        blk(base, i);
        blk(base + 620u, i + 1u);
        base += 1240u;
    }

    args.r[0] = rd32(0x8c0a6018u);
    (void)tc_call(0x8c03d84cu, &args);
}
