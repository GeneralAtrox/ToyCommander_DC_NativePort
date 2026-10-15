#include "tc_rt.h"

static u32 call_r4(u32 target, u32 r4)
{
    TcArgs a = {0};
    a.r[0] = r4;
    return tc_call(target, &a);
}

void fn_8c07abe0(s32 param_1)
{
    u32 r11;
    u32 r13;
    u32 r9;
    u32 r3;
    u32 r2;
    u32 r0;

    r11 = (u32)param_1;
    if (r11 == 0) {
        return;
    }

    if (rd32(0x8c1128c0) == r11) {
        wr32(0x8c1128c0, 0);
    }
    if (rd32(0x8c1128f0) == r11) {
        wr32(0x8c1128f0, 0);
    }
    if (rd32(0x8c1128c4) == r11) {
        wr32(0x8c1128c4, 0);
        wr32(0x8c0ad6a0, 0xfffffffeu);
        wr32(0x8c0ad6a4, 0);
        wr32(0x8c0ad6b8, 0xffffffffu);
        wr32(0x8c1128c8, 0);
    }

    call_r4(0x8c07ab6a, r11);

    r3 = rd32(r11 + 0x20);
    if (r3 != 0) {
        r9 = rd32(r11 + 0x4);
        r13 = rd32(r11 + 0x20);
        while ((s32)r9 > 0) {
            r2 = rd32(r13 + 0x14);
            if ((r2 & 0x40000u) != 0) {
                call_r4(0x8c0566da, rd32(r13 + 0x24));
            }
            r0 = rd32(r13 + 0x10);
            if (r0 == 0x1000u) {
                r3 = rd32(r13 + 0x20);
                if (r3 != 0) {
                    call_r4(0x8c04f102, rd32(r13 + 0x20));
                    wr32(r13 + 0x20, 0);
                }
            } else if (r0 == 0x80u) {
                r2 = rd32(r13 + 0x24);
                if (r2 != 0) {
                    call_r4(0x8c04f102, rd32(r13 + 0x24));
                    wr32(r13 + 0x24, 0);
                }
            }
            r9 = r9 - 1u;
            r13 = r13 + 0x54u;
        }
        call_r4(0x8c04f102, rd32(r11 + 0x20));
        wr32(r11 + 0x20, 0);
    }

    wr32(r11 + 0x4, 0);
    r3 = rd32(r11 + 0x70);
    if (r3 != 0) {
        call_r4(0x8c04f102, rd32(r11 + 0x70));
        wr32(r11 + 0x70, 0);
    }
    wr32(r11 + 0x6c, 0);
}
