#include "tc_rt.h"

/* Calls a guest function with r4..r6 set, returns its r0. */
static u32 call_r(u32 target, u32 r4, u32 r5, u32 r6)
{
    TcArgs args = { { r4, r5, r6, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f } };
    return tc_call(target, &args);
}

u32 fn_8c03af80(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u32 p1 = (u32)param_1;
    u32 p2 = (u32)param_2;
    u32 p3 = (u32)param_3;
    u32 p4 = (u32)param_4;
    u32 sp = 0x8cffdf6cu;
    u32 b1 = sp + 0x24u;
    u32 c1 = sp + 0x54u;
    u32 c2 = sp + 0x30u;
    u32 x;
    u32 r10;
    u32 y;
    u32 off;
    u32 flags;
    u32 rr;
    f32 a;
    f32 v0;
    f32 v1;
    f32 v2;

    x = rd32(p1 + 0x10cu);
    r10 = rd32(p1 + 0x108u);
    y = rd32(x + 0x20cu);
    if (y == 0u) {
        return 0u;
    }
    off = p4 * 12u;

    if (p3 == 2u) {
        flags = rd32(y + 0x48u);
        if ((flags & 0x800u) == 0u) {
            return 0u;
        }
        rr = rd32(y + 0x78u) + off;
        wrf32(b1 + 8u, 1.0f);
        wrf32(b1 + 4u, 0.0f);
        wrf32(b1, 0.0f);
        a = rdf32(rr);
        v0 = 0.0f * a;
        v1 = 0.0f * a;
        v2 = 1.0f * a;
        wrf32(b1 + 8u, v2);
        wrf32(b1 + 4u, v1);
        wrf32(b1, v0);
        call_r(0x8c062c48u, c1, 0u - rd32(rr + 4u), 0u);
        call_r(0x8c062d38u, p2 + 0x24u, c1, b1);
        call_r(0x8c062c48u, c1, rd32(rr + 8u), 0u);
        call_r(0x8c062ca0u, c2, 0x8000u, 0u);
        call_r(0x8c06161cu, sp, r10, c2);
        call_r(0x8c06161cu, p2, sp, c1);
    } else if (p3 == 3u) {
        flags = rd32(y + 0x48u);
        if ((flags & 0x100u) == 0u) {
            return 0u;
        }
        rr = rd32(y + 0x6cu) + off;
        wrf32(b1 + 8u, 0.0f);
        wrf32(b1 + 4u, 0.0f);
        wrf32(b1, -1.0f);
        a = rdf32(rr);
        v0 = -1.0f * a;
        v1 = 0.0f * a;
        v2 = 0.0f * a;
        wrf32(b1 + 8u, v2);
        wrf32(b1 + 4u, v1);
        wrf32(b1, v0);
        call_r(0x8c062cecu, c1, 0u - rd32(rr + 4u), 0u);
        call_r(0x8c062d38u, p2 + 0x24u, c1, b1);
        call_r(0x8c062c48u, c1, rd32(rr + 8u), 0u);
        call_r(0x8c062ca0u, c2, 0x4000u, 0u);
        call_r(0x8c06161cu, sp, r10, c2);
        call_r(0x8c06161cu, p2, sp, c1);
    } else if (p3 == 4u) {
        flags = rd32(y + 0x48u);
        if ((flags & 0x200u) == 0u) {
            return 0u;
        }
        rr = rd32(y + 0x70u) + off;
        wrf32(b1 + 8u, 0.0f);
        wrf32(b1 + 4u, 0.0f);
        wrf32(b1, 1.0f);
        a = rdf32(rr);
        v0 = 1.0f * a;
        v1 = 0.0f * a;
        v2 = 0.0f * a;
        wrf32(b1 + 8u, v2);
        wrf32(b1 + 4u, v1);
        wrf32(b1, v0);
        call_r(0x8c062cecu, c1, rd32(rr + 4u), 0u);
        call_r(0x8c062d38u, p2 + 0x24u, c1, b1);
        call_r(0x8c062c48u, c1, rd32(rr + 8u), 0u);
        call_r(0x8c062ca0u, c2, 0xffffc000u, 0u);
        call_r(0x8c06161cu, sp, r10, c2);
        call_r(0x8c06161cu, p2, sp, c1);
    } else {
        flags = rd32(y + 0x48u);
        if ((flags & 0x400u) == 0u) {
            return 0u;
        }
        rr = rd32(y + 0x74u) + off;
        wrf32(b1 + 8u, -1.0f);
        wrf32(b1 + 4u, 0.0f);
        wrf32(b1, 0.0f);
        a = rdf32(rr);
        v0 = 0.0f * a;
        v1 = 0.0f * a;
        v2 = -1.0f * a;
        wrf32(b1 + 8u, v2);
        wrf32(b1 + 4u, v1);
        wrf32(b1, v0);
        call_r(0x8c062c48u, c1, rd32(rr + 4u), 0u);
        call_r(0x8c062d38u, p2 + 0x24u, c1, b1);
        call_r(0x8c062c48u, c1, rd32(rr + 8u), 0u);
        call_r(0x8c06161cu, p2, r10, c1);
    }

    wr32(b1, rd32(p2 + 0x24u));
    wr32(b1 + 4u, rd32(p2 + 0x28u));
    wr32(b1 + 8u, rd32(p2 + 0x2cu));
    call_r(0x8c063198u, p2 + 0x24u, r10, b1);
    return 1u;
}
