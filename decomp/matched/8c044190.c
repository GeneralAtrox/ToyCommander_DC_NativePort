#include "tc_rt.h"

void fn_8c044190(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 sp = 0x8cffdfdcu; /* r15 after the prologue: locals at sp+0..sp+0xc */
    u32 base;
    u32 s;
    u32 m;
    u32 t;
    u32 q;
    u32 u;
    u32 v;
    u32 w;
    u32 i;
    u32 j;
    u32 k;
    u32 e;
    u32 idx;
    u32 link;
    u32 node;
    u32 nxt;
    u32 cnt;

    base = rd32(0x8c0c78a0u);
    s = rd32(base + 0xccu);
    wr32(sp + 4u, s + 0xacu);
    if (rd32(p + 8u) == 0xffffffffu) {
        return;
    }
    m = rd32(s + 0x3cu);
    t = rd32(s + 0x40u) * m;
    wr32(sp + 8u, t);
    q = rd32(p + 0x10u);
    u = t * q;
    v = m * rd32(p + 0xcu);
    wr32(sp + 0xcu, v);
    wr32(sp, q);
    if ((s32)q >= (s32)rd32(p + 0x1cu)) {
        return;
    }
    do {
        j = rd32(p + 0xcu);
        w = rd32(sp + 0xcu);
        while ((s32)j < (s32)rd32(p + 0x18u)) {
            k = rd32(p + 8u);
            if ((s32)k < (s32)rd32(p + 0x14u)) {
                do {
                    idx = k + u + w;
                    e = rd32(sp + 4u) + idx * 12u;
                    link = e;
                    node = rd32(e);
                    while (node != 0u) {
                        if (rd32(node + 4u) == rd32(p + 4u)) {
                            wr32(node + 8u, 0u);
                            nxt = rd32(node);
                            wr32(link, nxt);
                            cnt = rd32(s + 0x58u);
                            wr32(s + 0x58u, cnt - 1u);
                            break;
                        }
                        link = node;
                        node = rd32(node);
                    }
                    k = k + 1u;
                } while ((s32)k < (s32)rd32(p + 0x14u));
            }
            j = j + 1u;
            w = w + rd32(s + 0x3cu);
        }
        i = rd32(sp) + 1u;
        wr32(sp, i);
        u = u + rd32(sp + 8u);
    } while ((s32)i < (s32)rd32(p + 0x1cu));
}
