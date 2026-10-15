#include "tc_rt.h"

/* Copy 16 bytes (four 32-bit words) from guest src to guest dst. */
static void copy16(u32 dst, u32 src)
{
    wr32(dst, rd32(src));
    wr32(dst + 4, rd32(src + 4));
    wr32(dst + 8, rd32(src + 8));
    wr32(dst + 12, rd32(src + 12));
}

/* mov.b @rN,r0 / or #mask,r0 / mov.b r0,@rN */
static void or8(u32 addr, u8 mask)
{
    wr8(addr, (u8)(rd8(addr) | mask));
}

/* mov.b @rN,r0 / and #0x1f,r0 / or #0xe0,r0 / mov.b r0,@rN */
static void and_or8(u32 addr)
{
    wr8(addr, (u8)((rd8(addr) & 0x1f) | 0xe0));
}

/* bsr/jsr to a callee taking r4 and r5 (r6, r7 are not set by the original). */
static void call_r4_r5(u32 target, u32 r4, u32 r5)
{
    TcArgs args = { { r4, r5, 0, 0 }, { 0 } };
    (void)tc_call(target, &args);
}

void fn_8c055330(void)
{
    u32 src = 0x8c0a782c;
    u32 g1 = 0x8c0fc4dc;
    u32 g2 = 0x8c0fc51c;
    u32 g3 = 0x8c0fc4ec;
    u32 g4 = 0x8c0fc52c;
    u32 g5 = 0x8c0fc4fc;
    u32 g6 = 0x8c0fc50c;

    copy16(g1, src);
    copy16(g2, src);
    and_or8(g2 + 7);
    copy16(g3, src);
    or8(g3, 0x2);
    copy16(g4, src);
    or8(g4, 0x2);
    and_or8(g4 + 7);

    call_r4_r5(0x8c05514c, g5, 0);
    call_r4_r5(0x8c05514c, g6, 0);
    or8(g6, 0x2);
    call_r4_r5(0x8c05518e, 0x8c0fc53c, 0);
    call_r4_r5(0x8c0551b2, 0x8c0fc54c, 0);
    call_r4_r5(0x8c0551e2, 0x8c0fc55c, 0);
    call_r4_r5(0x8c05520a, 0x8c0fc59c, 0);
    call_r4_r5(0x8c05523c, 0x8c0fc56c, 0);
    call_r4_r5(0x8c055268, 0x8c0fc5ac, 0);
    call_r4_r5(0x8c0552a0, 0x8c0fc57c, 0);
    call_r4_r5(0x8c0552c0, 0x8c0fc58c, 0);
    call_r4_r5(0x8c0552ec, 0x8c0fc5bc, 0);
    call_r4_r5(0x8c05530c, 0x8c0fc5cc, 0);
}
