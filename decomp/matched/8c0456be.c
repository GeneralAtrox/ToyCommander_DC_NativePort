#include "tc_rt.h"

u32 fn_8c0456be(s32 param_1)
{
    u32 p = (u32)param_1;
    u32 pg;
    u32 b;
    u32 ent;
    u32 c;
    u32 s8;
    u32 s18;
    u32 row;
    u32 node;
    u32 o;
    u32 x;
    u32 flags;
    s32 i;
    s32 j;
    s32 k;

    if (rd32(p + 0x100) == 0) {
        return 0;
    }
    pg = rd32(0x8c0c78a0);
    b = rd32(pg + 0xcc);
    ent = b + 0xac;
    if (rd32(p + 0xc) == 0xffffffffu) {
        return 0;
    }
    wr32(b, rd32(b) + 1);
    c = rd32(b + 0x40) * rd32(b + 0x3c);
    s8 = c * rd32(p + 0x14);
    s18 = rd32(b + 0x3c) * rd32(p + 0x10);

    for (i = (s32)rd32(p + 0x14); i < (s32)rd32(p + 0x20); i++) {
        row = s18;
        for (j = (s32)rd32(p + 0x10); j < (s32)rd32(p + 0x1c); j++) {
            for (k = (s32)rd32(p + 0xc); k < (s32)rd32(p + 0x18); k++) {
                node = rd32(ent + 12u * (s8 + (u32)k + row));
                while (node != 0) {
                    if (rd32(node + 8) == 1) {
                        o = rd32(node + 4);
                        if (rd32(o + 0x6c) != rd32(b)) {
                            wr32(o + 0x6c, rd32(b));
                            flags = rd32(o + 0x64);
                            if ((flags & 2) == 0 && (flags & 0x80) != 0 && (flags & 4) != 0) {
                                x = rd32(o + 0x108);
                                if (rd32(x + 0x34) != 0) {
                                    TcArgs a1 = { { p + 0xcc, x, 0, 0 }, { 0.0f } };
                                    if (tc_call(0x8c05f9bc, &a1) != 0) {
                                        TcArgs a2 = { { rd32(p + 0xc4), rd32(p + 0xc8), o, 0 }, { 0.0f } };
                                        if (tc_call(0x8c010cd0, &a2) != 0) {
                                            TcArgs a3 = { { p, 0, 0, 0 }, { 0.0f } };
                                            (void)tc_call(0x8c010f10, &a3);
                                            return 1;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    node = rd32(node);
                }
            }
            row += rd32(b + 0x3c);
        }
        s8 += c;
    }
    return 0;
}
