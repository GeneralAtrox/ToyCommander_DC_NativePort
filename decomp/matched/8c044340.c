#include "tc_rt.h"

void fn_8c044340(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 sp = 0x8cffdfdcu;
    u32 g;
    u32 b;
    u32 i12;
    u32 v;
    u32 s;
    u32 m;
    u32 r;
    u32 j;
    u32 k;
    u32 a;
    u32 pslot;
    u32 node;

    /* callee-saved pushes: r13, r12, r11, r10, r8 */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(8));

    g = rd32(0x8c0c78a0u);
    b = rd32(g + 0xccu);
    wr32(sp + 4u, b + 0xacu);

    if (rd32(p + 8u) != 0xffffffffu) {
        i12 = rd32(b + 0x40u) * rd32(b + 0x3cu);
        wr32(sp + 8u, i12);
        v = i12 * rd32(p + 0x10u);
        wr32(sp + 0xcu, rd32(p + 0xcu) * rd32(b + 0x3cu));
        s = rd32(p + 0x10u);
        wr32(sp, s);

        if ((s32)s < (s32)rd32(p + 0x1cu)) {
            do {
                m = rd32(p + 0xcu);
                r = rd32(sp + 0xcu);
                if ((s32)m < (s32)rd32(p + 0x18u)) {
                    do {
                        j = rd32(p + 8u);
                        if ((s32)j < (s32)rd32(p + 0x14u)) {
                            do {
                                k = j + v + r;
                                a = rd32(sp + 4u) + k * 12u;
                                pslot = a + 4u;
                                node = rd32(pslot);
                                while (node != 0u) {
                                    if (rd32(node + 4u) == rd32(p + 4u)) {
                                        wr32(node + 8u, 0u);
                                        wr32(pslot, rd32(node));
                                        wr32(b + 0x58u, rd32(b + 0x58u) - 1u);
                                        break;
                                    }
                                    pslot = node;
                                    node = rd32(node);
                                }
                                j = j + 1u;
                            } while ((s32)j < (s32)rd32(p + 0x14u));
                        }
                        m = m + 1u;
                        r = r + rd32(b + 0x3cu);
                    } while ((s32)m < (s32)rd32(p + 0x18u));
                }

                s = rd32(sp) + 1u;
                wr32(sp, s);
                v = v + rd32(sp + 8u);
            } while ((s32)s < (s32)rd32(p + 0x1cu));
        }
    }
}
