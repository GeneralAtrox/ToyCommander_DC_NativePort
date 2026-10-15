#include "tc_rt.h"

static u32 call_a(u32 arg)
{
    TcArgs args = {0};
    args.r[0] = arg;
    return tc_call(0x8c03b8ba, &args);
}

static u32 call_b(u32 arg)
{
    TcArgs args = {0};
    args.r[0] = arg;
    return tc_call(0x8c03b938, &args);
}

/* One block of the original: p is the current r13. */
static void slot_block(u32 p)
{
    u32 r;

    if ((rd32(p) & 0xbu) == 0u) {
        wr32(p + 140u, 0u);
        return;
    }
    if (rd32(p + 132u) == 0u) {
        wr32(p + 140u, 0u);
        return;
    }
    if (call_a(rd32(p + 132u)) == 0u) {
        wr32(p + 140u, 0u);
        return;
    }
    r = call_b(rd32(p + 132u));
    wr32(p + 140u, r);
}

void fn_8c040040(void)
{
    u32 p = 0x8c0d5904u;

    slot_block(p);
    p += 620u;
    slot_block(p);
    p += 620u;
    slot_block(p);
    p += 620u;
    slot_block(p);
}
