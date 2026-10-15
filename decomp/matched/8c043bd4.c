#include "tc_rt.h"

void fn_8c043bd4(u32 param_1, u32 param_2)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    TcArgs none = {{0}, {0}, {0}, {0}};
    u32 base;
    u32 b3c;
    u32 v10;
    u32 acc;
    u32 i;
    u32 arr;
    u32 rowoff;
    u32 r8;
    u32 j;
    u32 k;
    u32 idx;
    u32 addr;
    u32 p;

    base = rd32(rd32(0x8c0c78a0) + 0xcc);
    arr = base + 0xac;
    args.r[0] = param_2 + 8;
    args.r[1] = param_1;
    args.r[2] = 0x18;
    (void)tc_call(0x8c04efa8, &args);

    b3c = rd32(base + 0x3c);
    v10 = rd32(base + 0x40) * b3c;
    i = rd32(param_1 + 8);
    acc = i * v10;
    rowoff = rd32(param_1 + 4) * b3c;
    if ((s32)i >= (s32)rd32(param_1 + 0x14)) {
        return;
    }

    do {
        r8 = rowoff;
        j = rd32(param_1 + 4);
        if ((s32)j < (s32)rd32(param_1 + 0x10)) {
            do {
                k = rd32(param_1);
                if ((s32)k < (s32)rd32(param_1 + 0xc)) {
                    do {
                        wr32(base + 0x58, rd32(base + 0x58) + 1);
                        idx = acc + k + r8;
                        p = tc_call(0x8c04362c, &none);
                        k = k + 1;
                        addr = arr + idx * 12;
                        wr32(p, rd32(addr + 4));
                        wr32(p + 4, rd32(param_2 + 4));
                        wr32(p + 8, rd32(param_2));
                        wr32(addr + 4, p);
                    } while ((s32)k < (s32)rd32(param_1 + 0xc));
                }
                j = j + 1;
                r8 = r8 + rd32(base + 0x3c);
            } while ((s32)j < (s32)rd32(param_1 + 0x10));
        }
        i = i + 1;
        acc = acc + v10;
    } while ((s32)i < (s32)rd32(param_1 + 0x14));
}
