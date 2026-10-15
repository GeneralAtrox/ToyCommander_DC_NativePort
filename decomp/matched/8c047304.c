#include "tc_rt.h"

/* Argument block for a call: r4..r6 as given, r7 and the float and stack slots zero. */
static TcArgs make_args(u32 r4, u32 r5, u32 r6)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = 0;
    for (i = 0; i < 8; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = 0;
    }
    return a;
}

u32 fn_8c047304(u32 param_1)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes 7 words (0x1c bytes) and
       subtracts 0x58, so the frame base is 0x8cffe000 - 0x74. */
    u32 sp = 0x8cffdf8c;
    u32 g;
    u32 p;
    u32 r8;
    u32 r4;
    u32 product;
    u32 k;
    u32 idx;
    u32 cur;
    u32 obj;
    u32 v;
    u32 p0;
    TcArgs a;

    wr32(sp + 0x08, param_1);

    a = make_args(sp + 0x1c, 0, 0);
    tc_call(0x8c0447d0, &a);

    a = make_args(rd32(sp + 0x08), sp + 0x1c, sp + 0x40);
    tc_call(0x8c043490, &a);

    g = rd32(0x8c0c78a0);
    p = rd32(g + 0xcc);
    wr32(sp + 0x18, p + 0xac);

    if (!(rdf32(p + 0x18) > rdf32(sp + 0x40))) return 0;
    if (!(rdf32(p + 0x1c) > rdf32(sp + 0x44))) return 0;
    if (!(rdf32(p + 0x20) > rdf32(sp + 0x48))) return 0;
    if (!(rdf32(sp + 0x4c) > rdf32(p + 0x0c))) return 0;
    if (!(rdf32(sp + 0x50) > rdf32(p + 0x10))) return 0;
    if (!(rdf32(sp + 0x54) > rdf32(p + 0x14))) return 0;

    a = make_args(sp + 0x28, sp + 0x40, 0);
    tc_call(0x8c04494e, &a);

    if (rd32(sp + 0x28) == rd32(sp + 0x34)) return 0;
    if (rd32(sp + 0x2c) == rd32(sp + 0x38)) return 0;
    if (rd32(sp + 0x30) == rd32(sp + 0x3c)) return 0;

    a = make_args(0, 0, 0);
    tc_call(0x8c044860, &a);

    r4 = rd32(p + 0x3c);
    product = rd32(p + 0x40) * r4;
    wr32(sp + 0x00, product);
    wr32(sp + 0x0c, product * rd32(sp + 0x30));
    wr32(sp + 0x14, rd32(sp + 0x2c) * r4);
    wr32(sp + 0x04, rd32(sp + 0x30));

    while ((s32)rd32(sp + 0x04) < (s32)rd32(sp + 0x3c)) {
        r8 = rd32(sp + 0x14);
        wr32(sp + 0x10, rd32(sp + 0x2c));

        while ((s32)rd32(sp + 0x10) < (s32)rd32(sp + 0x38)) {
            for (k = rd32(sp + 0x28); (s32)k < (s32)rd32(sp + 0x34); k++) {
                idx = rd32(sp + 0x0c) + k + r8;
                cur = rd32(rd32(sp + 0x18) + idx * 12);

                while (cur != 0) {
                    if (rd32(cur + 0x08) == 1) {
                        obj = rd32(cur + 0x04);
                        p0 = rd32(p);
                        if (rd32(obj + 0x6c) != p0) {
                            wr32(obj + 0x6c, rd32(p));
                            if ((s32)rd32(rd32(obj + 0x100)) >= 5) {
                                v = rd32(obj + 0x64);
                                if ((v & 2) == 0 && (v & 8) != 0 && (v & 4) != 0) {
                                    a = make_args(rd32(sp + 0x08), sp + 0x1c, rd32(obj + 0x108));
                                    if (tc_call(0x8c05fc28, &a) != 0) {
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                    cur = rd32(cur);
                }
            }
            wr32(sp + 0x10, rd32(sp + 0x10) + 1);
            r8 = r8 + rd32(p + 0x3c);
        }

        wr32(sp + 0x04, rd32(sp + 0x04) + 1);
        wr32(sp + 0x0c, rd32(sp + 0x0c) + rd32(sp + 0x00));
    }

    return 0;
}
