#include "tc_rt.h"

u32 fn_8c033b2c(s32 param_1, s32 param_2, s32 param_3, s32 param_4)
{
    u32 g = 0x8c0c78a0;
    u32 table;
    u32 entry;
    u32 r13 = 0;
    u32 cnt;
    u32 r7 = (u32)param_4;
    s32 r11 = 0;

    if (param_2 == 0) {
        return 0;
    }
    if (rd32(rd32(g) + 0x138) == rd32(rd32(g) + 0x13c)) {
        return 0;
    }
    table = rd32(rd32(g) + 0x1c8);
    entry = rd32(table + (((u32)param_2 - 1u) << 2));
    wr32(0x8cffdff0, entry);
    wr32(entry + 0x38c, rd32(entry + 0x38c) + 1u);

    if (rd32(rd32(g) + 0x134) != 0) {
        r13 = rd32(rd32(g) + 0x134);
        wr32(rd32(g) + 0x134, 0);
    } else {
        r13 = rd32(rd32(g) + 0x12c);
        r11 = (s32)rd32(rd32(g) + 0x138);
        while (r11 > 0 && rd32(r13 + 4) != 0) {
            r11 -= 1;
            r13 += 28;
        }
    }

    r7 += 1u;
    cnt = rd32(rd32(g) + 0x140);
    wr32(rd32(g) + 0x140, cnt + 1u);
    wr32(r13, cnt);
    wr32(r13 + 4, r7);
    wr32(r13 + 0xc, 0);
    wr32(r13 + 0x10, (u32)param_1);
    wr32(r13 + 0x14, (u32)param_2);
    wr32(r13 + 0x18, (u32)param_3);
    wr32(r13 + 8, rd32(rd32(g) + 0x130));
    wr32(rd32(g) + 0x130, r13);
    wr32(rd32(g) + 0x13c, rd32(rd32(g) + 0x13c) + 1u);
    return 1;
}
