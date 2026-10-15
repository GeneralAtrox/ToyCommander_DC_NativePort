#include "tc_rt.h"

u32 fn_8c045592(s32 param_1)
{
    u32 p = (u32)param_1;
    /* r15 after "add #-0x20,r15": the locals live at fp+0x00..fp+0x1c */
    u32 fp = 0x8cffdfc4u;
    u32 g;
    u32 q;
    u32 s;
    u32 node;
    u32 n;
    u32 c;
    u32 r9;
    u32 x;
    u32 r;
    u32 i;
    TcArgs args;

    s = rd32(p + 0x108u);
    wr32(fp + 0x10u, s);
    if (rd32(s + 0x34u) == 0) {
        return 0;
    }

    g = rd32(0x8c0c78a0u);
    q = rd32(g + 0xccu);
    wr32(fp + 0x1cu, q + 0xacu);
    if (rd32(p + 0xacu) == 0xffffffffu) {
        return 0;
    }

    wr32(q, rd32(q) + 1u);
    wr32(fp + 0x04u, rd32(q + 0x40u) * rd32(q + 0x3cu));
    wr32(fp + 0x08u, rd32(p + 0xb4u) * rd32(fp + 0x04u));
    wr32(fp + 0x18u, rd32(p + 0xb0u) * rd32(q + 0x3cu));
    wr32(fp + 0x00u, rd32(p + 0xb4u));

    while ((s32)rd32(fp + 0x00u) < (s32)rd32(p + 0xc0u)) {
        wr32(fp + 0x14u, rd32(fp + 0x18u));
        wr32(fp + 0x0cu, rd32(p + 0xb0u));

        while ((s32)rd32(fp + 0x0cu) < (s32)rd32(p + 0xbcu)) {
            r9 = rd32(p + 0xacu);

            while ((s32)r9 < (s32)rd32(p + 0xb8u)) {
                x = rd32(fp + 0x08u) + r9 + rd32(fp + 0x14u);
                node = rd32(12u * x + rd32(fp + 0x1cu));

                while (node != 0) {
                    if (rd32(node + 0x08u) == 1) {
                        n = rd32(node + 0x04u);
                        c = rd32(q);
                        if (rd32(n + 0x6cu) != c) {
                            wr32(n + 0x6cu, rd32(q));
                            if (n != p &&
                                (rd32(n + 0x64u) & 0x22u) == 0 &&
                                (rd32(n + 0x64u) & 0x4u) != 0) {
                                r = rd32(n + 0x108u);
                                if (rd32(r + 0x34u) != 0) {
                                    args.r[0] = rd32(fp + 0x10u);
                                    args.r[1] = r;
                                    args.r[2] = 0;
                                    args.r[3] = 0;
                                    for (i = 0; i < 8; i++) {
                                        args.fr[i] = 0.0f;
                                        args.s[i] = rd32(fp + 4u * i);
                                    }
                                    if (tc_call(0x8c05f9bcu, &args) != 0) {
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                    node = rd32(node);
                }

                r9 = r9 + 1u;
            }

            wr32(fp + 0x0cu, rd32(fp + 0x0cu) + 1u);
            wr32(fp + 0x14u, rd32(fp + 0x14u) + rd32(q + 0x3cu));
        }

        wr32(fp + 0x00u, rd32(fp + 0x00u) + 1u);
        wr32(fp + 0x08u, rd32(fp + 0x08u) + rd32(fp + 0x04u));
    }

    return 0;
}
