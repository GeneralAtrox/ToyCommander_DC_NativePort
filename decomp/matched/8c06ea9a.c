#include "tc_rt.h"

void fn_8c06ea9a(u32 param_1)
{
    TcArgs args = {{0}, {0}, {0}, {0}};
    u32 r2;
    u32 r3;
    u32 r11;
    u32 r13;

    r13 = rd32(param_1);
    if (r13 != 0) {
        do {
            r2 = rd32(param_1 + 0x14);
            r11 = rd32(r13);
            if (r2 != 0) {
                r3 = rd32(param_1 + 0x14);
                args.r[0] = rd32(r13 + 0x4);
                (void)tc_call(r3, &args);
            }
            args.r[0] = r13;
            (void)tc_call(0x8c04f102u, &args);
            r13 = r11;
        } while (r13 != 0);
    }
    wr32(param_1, 0);
}
