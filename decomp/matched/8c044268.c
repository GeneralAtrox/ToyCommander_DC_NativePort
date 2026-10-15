#include "tc_rt.h"

void fn_8c044268(s32 param_1)
{
    u32 p;
    u32 sp;
    u32 g;
    u32 b;
    u32 f3c;
    u32 f40;
    u32 zq;
    u32 p10;
    u32 pc;
    u32 ybase;
    u32 r8;
    u32 r11;
    u32 r12;
    u32 r6;
    u32 idx;
    u32 entry;
    u32 prev;
    u32 node;
    u32 z;

    p = (u32)param_1;
    /* r15 after the prologue; the frame locals are at sp+0 .. sp+12 */
    sp = 0x8cffdfdcu;
    g = rd32(0x8c0c78a0u);
    b = rd32(g + 0xccu);
    wr32(sp + 4u, b + 0xacu);
    if (rd32(p + 8u) == 0xffffffffu) {
        return;
    }
    f3c = rd32(b + 0x3cu);
    f40 = rd32(b + 0x40u);
    zq = f40 * f3c;
    wr32(sp + 8u, zq);
    p10 = rd32(p + 0x10u);
    pc = rd32(p + 0xcu);
    r8 = zq * p10;
    ybase = f3c * pc;
    wr32(sp + 0xcu, ybase);
    wr32(sp + 0u, p10);
    if ((s32)p10 >= (s32)rd32(p + 0x1cu)) {
        return;
    }
    for (;;) {
        r12 = rd32(p + 0xcu);
        r11 = rd32(sp + 0xcu);
        if ((s32)r12 < (s32)rd32(p + 0x18u)) {
            do {
                r6 = rd32(p + 8u);
                while ((s32)r6 < (s32)rd32(p + 0x14u)) {
                    idx = r6 + r8 + r11;
                    entry = rd32(sp + 4u) + idx * 12u;
                    prev = entry + 8u;
                    node = rd32(prev);
                    while (node != 0u) {
                        if (rd32(node + 4u) == rd32(p + 4u)) {
                            wr32(node + 8u, 0u);
                            wr32(prev, rd32(node));
                            wr32(b + 0x58u, rd32(b + 0x58u) - 1u);
                            break;
                        }
                        prev = node;
                        node = rd32(node);
                    }
                    r6 = r6 + 1u;
                }
                r12 = r12 + 1u;
                r11 = r11 + rd32(b + 0x3cu);
            } while ((s32)r12 < (s32)rd32(p + 0x18u));
        }
        z = rd32(sp) + 1u;
        wr32(sp, z);
        r8 = r8 + rd32(sp + 8u);
        if ((s32)z >= (s32)rd32(p + 0x1cu)) {
            break;
        }
    }
}
