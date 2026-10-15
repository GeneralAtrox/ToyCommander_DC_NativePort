#include "tc_rt.h"

/* Call a two- or three-argument original function that takes integer arguments only. */
static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs args = { { r4, r5, r6, 0u }, { 0.0f }, { 0u } };
    return tc_call(target, &args);
}

/* Copy three words from a to b in the order the original does (load, load, store, store, load, store). */
static void copy_block(u32 a, u32 b)
{
    u32 w0 = rd32(a);
    u32 w1 = rd32(a + 4u);
    wr32(b, w0);
    wr32(b + 4u, w1);
    w0 = rd32(a + 8u);
    wr32(b + 8u, w0);
}

/* Two float subtractions: b.x -= *x and b.z -= *y, each stored back in place. */
static void fix_pair(u32 b, u32 x, u32 y)
{
    f32 f2 = rdf32(b);
    f32 f3 = rdf32(x);
    f2 = f2 - f3;
    wrf32(b, f2);
    f3 = rdf32(y);
    f2 = rdf32(b + 8u);
    f2 = f2 - f3;
    wrf32(b + 8u, f2);
}

void fn_8c037b22(s32 param_1, u32 param_2, u32 param_3)
{
    u32 obj = (u32)param_1;
    u32 a = param_2;
    u32 b = param_3;
    /* r15 at entry is 0x8cffe000; after the pushes and add #-0x28 it is 0x3c lower. */
    u32 frame = 0x8cffe000u - 0x3cu;
    u32 p = rd32(obj + 0x3cu);
    u32 q = p + 4u;
    u8 kind = rd8(p);

    if (kind == 0u) {
        call_r(0x8c062696u, frame + 4u, q + 0x1cu, q + 0x40u);
        call_r(0x8c0377b8u, obj, frame + 4u, 0u);
        copy_block(a, b);
        fix_pair(b, q + 0x10u, q + 0x18u);
        call_r(0x8c0355deu, b, frame + 0x1cu, 0u);
        call_r(0x8c0355deu, a, q + 0x10u, 0u);
        call_r(0x8c0355a0u, a, frame + 0x10u, 0u);
    } else if (kind == 1u) {
        f32 f6 = rdf32(q + 0xcu);
        TcArgs args = { { frame + 0x1cu, 0u, 0u, 0u }, { 0.0f, -f6, f6 }, { 0u } };
        wrf32(frame, f6);
        tc_call(0x8c035558u, &args);
        call_r(0x8c062d38u, frame + 0x1cu, obj, frame + 0x1cu);
        copy_block(a, b);
        fix_pair(b, q, q + 8u);
        call_r(0x8c0355deu, a, q, 0u);
    } else {
        return;
    }
    call_r(0x8c0355beu, obj + 0x24u, a, frame + 0x1cu);
}
