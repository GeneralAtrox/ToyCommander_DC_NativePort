#include "tc_rt.h"

u32 fn_8c045808(s32 param_1)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    u32 self = (u32)param_1;
    u32 obj;
    u32 ctx;
    u32 g;
    u32 p9;
    u32 p10;
    u32 base2;
    u32 iVar13;
    u32 sp0c;
    u32 sp1c;
    u32 sp14;
    s32 i;
    s32 j;
    s32 k;
    u32 slot;
    u32 node;
    u32 n12;
    u32 n108;
    u32 flags;
    u32 v204;

    obj = rd32(self + 264);
    ctx = rd32(self + 268);
    if (rd32(obj + 0x34) == 0) {
        return 0;
    }

    g = rd32(0x8c0c78a0u);
    p9 = rd32(g + 0xcc);
    p10 = self + 172;
    base2 = p9 + 172;
    if (rd32(p10) == 0xffffffffu) {
        return 0;
    }

    wr32(p9, rd32(p9) + 1);
    iVar13 = rd32(p9 + 0x40);
    iVar13 = iVar13 * rd32(p9 + 0x3c);
    sp0c = rd32(p10 + 8);
    sp0c = sp0c * iVar13;
    sp1c = rd32(p10 + 4);
    sp1c = sp1c * rd32(p9 + 0x3c);

    i = (s32)rd32(p10 + 8);
    while (i < (s32)rd32(p10 + 0x14)) {
        sp14 = sp1c;
        j = (s32)rd32(p10 + 4);
        while (j < (s32)rd32(p10 + 0x10)) {
            k = (s32)rd32(p10);
            while (k < (s32)rd32(p10 + 0xc)) {
                slot = base2 + 12u * (sp0c + (u32)k + sp14);
                node = rd32(slot);
                while (node != 0) {
                    if (rd32(node + 8) == 1) {
                        n12 = rd32(node + 4);
                        if (rd32(n12 + 0x6c) != rd32(p9)) {
                            wr32(n12 + 0x6c, rd32(p9));
                            flags = rd32(n12 + 100);
                            if ((flags & 2) == 0 && (flags & 0x80) != 0 && (flags & 4) != 0) {
                                n108 = rd32(n12 + 264);
                                if (rd32(n108 + 0x34) != 0) {
                                    args.r[0] = obj;
                                    args.r[1] = n108;
                                    if (tc_call(0x8c05f9bcu, &args) != 0) {
                                        args.r[1] = rd32(ctx + 200);
                                        args.r[0] = rd32(ctx + 196);
                                        args.r[2] = n12;
                                        if (tc_call(0x8c010cd0u, &args) != 0) {
                                            v204 = rd32(ctx + 204);
                                            if (v204 == 0) {
                                                wr32(ctx + 208, 0xffffffffu);
                                            } else {
                                                wr32(ctx + 208, rd32(0x8c0a76c4u) + v204);
                                            }
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    node = rd32(node);
                }
                k = k + 1;
            }
            j = j + 1;
            sp14 = sp14 + rd32(p9 + 0x3c);
        }
        i = i + 1;
        sp0c = sp0c + iVar13;
    }

    return 0;
}
