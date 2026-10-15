#include "tc_rt.h"

/* Argument block with r4/r5 set; fr0..fr7 and the stack words stay zero. */
static TcArgs regs2(u32 a0, u32 a1)
{
    TcArgs a = { { a0, a1, 0u, 0u }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } };
    return a;
}

void fn_8c04630a(s32 param_1)
{
    /* r15 is 0x8cffe000 at entry; 7 register pushes and "add #-0xc,r15" leave 40 bytes below it. */
    u32 frame = 0x8cffe000u - 40u;
    u32 base = (u32)param_1;
    u32 p;
    u32 q;
    u32 nx;
    u32 ny;
    u32 x;
    u32 y;
    u32 z;
    u32 idx;
    u32 node;
    u32 owner;
    u32 t;
    u32 r10 = 0u;
    TcArgs a;

    if (rd32(base + 0x84u) == 0u) {
        return;
    }

    /* 0x8c04365e(frame, param_1 + 0x1a8) */
    a = regs2(frame, base + 0x1a8u);
    tc_call(0x8c04365eu, &a);

    p = rd32(0x8c0c78a0u);
    x = rd32(frame);
    q = rd32(p + 0xccu);
    y = rd32(frame + 4u);
    z = rd32(frame + 8u);

    /* in-range test: x < N[0x3c], y < N[0x40], z < N[0x44] (signed), and x, y, z >= 0 */
    if (!((s32)x < (s32)rd32(q + 0x3cu) && (s32)y < (s32)rd32(q + 0x40u) &&
          (s32)z < (s32)rd32(q + 0x44u) && (s32)x >= 0 && (s32)y >= 0 && (s32)z >= 0)) {
        return;
    }

    nx = rd32(q + 0x3cu);
    ny = rd32(q + 0x40u);
    idx = x + y * nx + z * ny * nx;
    node = rd32(q + 0xacu + 12u * idx + 4u);

    while (node != 0u) {
        if (rd32(node + 8u) == 7u) {
            owner = rd32(node + 4u);
            t = rd32(owner + 0x60u);
            if (rd32(t + 4u) == 0xbu) {
                /* 0x8c04993c(param_1 + 0x1a8, t) */
                a = regs2(base + 0x1a8u, t);
                if (tc_call(0x8c04993cu, &a) != 0u) {
                    /* 0x8c018dec(rd32(t + 0x18), t + 0x1c) */
                    a = regs2(rd32(t + 0x18u), t + 0x1cu);
                    r10 = tc_call(0x8c018decu, &a);
                }
            }
        }
        node = rd32(node);
    }

    if (r10 == 0u) {
        /* 0x8c052196() */
        a = regs2(0u, 0u);
        tc_call(0x8c052196u, &a);
    }
}
