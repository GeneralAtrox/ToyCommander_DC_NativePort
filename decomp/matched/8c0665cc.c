#include "tc_rt.h"

/* Calls 0x8c0682e4(P, x) with r4 = P and r5 = x. */
static void call_f(u32 p, u32 x)
{
    TcArgs a = { { p, x, 0u, 0u }, { 0 }, { 0 } };
    tc_call(0x8c0682e4u, &a);
}

/* Calls 0x8c04ea84(x) with r4 = x and returns its r0. */
static u32 call_g(u32 x)
{
    TcArgs a = { { x, 0u, 0u, 0u }, { 0 }, { 0 } };
    return tc_call(0x8c04ea84u, &a);
}

/* Loads the word at src, then calls f(p, q) if the byte at p is nonzero, then f(p, word). */
static void guarded(u32 p, u32 q, u32 src)
{
    u32 v = rd32(src);
    if (rd8(p) != 0) {
        call_f(p, q);
    }
    call_f(p, v);
}

u32 fn_8c0665cc(s32 param_1)
{
    u32 base = (u32)param_1;
    u32 p = 0x8c0fd6b8u;
    u32 q = 0x8c0a0a78u;
    u32 flags;
    u32 mode;
    u32 ret;

    flags = rd32(base + 0x8u);
    wr8(p, 0);
    mode = rd32(base + 0x4u);

    if (mode == 3u) {
        if ((flags & 0x4u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x00u);
        if ((flags & 0x2u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x04u);
        if ((flags & 0x1u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x08u);
        if ((flags & 0x400u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x0cu);
        if ((flags & 0x200u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x10u);
        if ((flags & 0x100u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x14u);
        if ((flags & 0x20000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x18u);
        if ((flags & 0x10000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x1cu);
        if ((flags & 0x8u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x20u);
        if ((flags & 0x10000000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x24u);
        if ((flags & 0x20000000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x28u);
        if ((flags & 0x40000000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x2cu);
        if ((flags & 0x80000000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x30u);
        if ((flags & 0x1000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x34u);
        if ((flags & 0x2000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x38u);
        if ((flags & 0x4000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x3cu);
        if ((flags & 0x8000u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x40u);
        if ((flags & 0x10u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x44u);
        if ((flags & 0x20u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x48u);
        if ((flags & 0x40u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x4cu);
        if ((flags & 0x80u) != 0u) guarded(p, q, 0x8c0a84e8u + 0x50u);

        call_f(p, 0x8c0a0a7cu);
        ret = call_g(rd32(base + 0xcu));
        call_f(p, ret);
        call_f(p, 0x8c0a0a84u);
    } else if (mode == 2u) {
        if ((flags & 0x1u) != 0u) guarded(p, q, 0x8c0a84dcu + 0x00u);
        if ((flags & 0x2u) != 0u) guarded(p, q, 0x8c0a84dcu + 0x04u);
        if ((flags & 0x4u) != 0u) guarded(p, q, 0x8c0a84dcu + 0x08u);
    }

    return p;
}
