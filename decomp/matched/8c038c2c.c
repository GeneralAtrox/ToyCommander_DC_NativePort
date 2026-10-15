#include "tc_rt.h"

static u32 call_b7e(u32 arg)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    args.r[0] = arg;
    return tc_call(0x8c038b7eu, &args);
}

static void call_b3e(u32 arg)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    args.r[0] = arg;
    (void)tc_call(0x8c038b3eu, &args);
}

void fn_8c038c2c(void)
{
    /* r15 at the call site: the local frame (x at +0, y at +4, z at +8). */
    u32 sp = 0x8cffdfdcu;
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 g;
    u32 a;
    u32 a2;
    u32 b;
    u32 base;
    u32 c;
    u32 n;
    u32 r13;
    u32 node;
    u32 idx;
    u32 counter;
    s32 x;
    s32 y;
    s32 z;
    int ok;

    wr32(0x8c0a72c0u, 0);
    g = rd32(0x8c0c78a0u);
    a = rd32(g + 0xccu);
    b = rd32(g + 0xc0u);
    base = a + 0xacu;
    if (rd32(b + 0x58u) != 0) {
        args.r[0] = sp;
        args.r[1] = 0x8c0fd5e0u;
        (void)tc_call(0x8c04365eu, &args);

        g = rd32(0x8c0c78a0u);
        a2 = rd32(g + 0xccu);
        x = (s32)rd32(sp);
        ok = x < (s32)rd32(a2 + 0x3cu);
        if (ok) {
            y = (s32)rd32(sp + 4u);
            ok = y < (s32)rd32(a2 + 0x40u);
        }
        if (ok) {
            z = (s32)rd32(sp + 8u);
            ok = z < (s32)rd32(a2 + 0x44u);
        }
        if (ok) {
            ok = x >= 0;
        }
        if (ok) {
            ok = (s32)rd32(sp + 4u) >= 0;
        }
        if (ok) {
            ok = (s32)rd32(sp + 8u) >= 0;
        }

        if (ok) {
            x = (s32)rd32(sp);
            y = (s32)rd32(sp + 4u);
            z = (s32)rd32(sp + 8u);
            idx = (u32)z * rd32(a + 0x40u) * rd32(a + 0x3cu);
            idx = idx + (u32)y * rd32(a + 0x3cu);
            idx = idx + (u32)x;
            node = rd32(base + idx * 12u + 4u);
            while (node != 0) {
                if (rd32(node + 8u) == 8u) {
                    r13 = rd32(node + 4u);
                    if (call_b7e(r13) != 0) {
                        counter = rd32(0x8c0a72c0u);
                        wr32(0x8c0a72c0u, counter + 1u);
                        wr32(0x8c0d58a4u + counter * 4u, r13);
                        call_b3e(r13);
                    }
                }
                node = rd32(node);
            }
        } else {
            g = rd32(0x8c0c78a0u);
            c = rd32(g + 0xc4u);
            b = rd32(g + 0xc0u);
            n = rd32(b + 0x58u);
            r13 = c;
            if ((s32)n > 0) {
                do {
                    if (call_b7e(r13) != 0) {
                        call_b3e(r13);
                        counter = rd32(0x8c0a72c0u);
                        wr32(0x8c0a72c0u, counter + 1u);
                        wr32(0x8c0d58a4u + counter * 4u, r13);
                    }
                    r13 = r13 + 372u;
                    n = n - 1u;
                } while ((s32)n > 0);
            }
        }
    }
}
