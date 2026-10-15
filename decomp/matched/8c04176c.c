#include "tc_rt.h"

void fn_8c04176c(void)
{
    TcArgs args;
    u32 r13;
    s32 r12;
    u32 r11;

    if (rd32(0x8c0d6470) == 0) {
        return;
    }
    r13 = rd32(0x8c0d6468);
    if (r13 != 0) {
        r12 = (s32)rd32(0x8c0d646c);
        while (r12 > 0) {
            r11 = r13;
            if (r11 != 0) {
                if (rd32(0x8c0a7788) == 2) {
                    args.r[0] = r11;
                    tc_call(0x8c058d26, &args);
                }
                args.r[0] = r11;
                args.r[1] = 0x28;
                tc_call(0x8c04eed8, &args);
            }
            r12 -= 1;
            r13 += 0x3c;
        }
    }
    wr32(0x8c0d644c, rd32(0x8c0d6464));
    wr32(0x8c0d6470, 0);
}
