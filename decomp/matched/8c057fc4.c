#include "tc_rt.h"

void fn_8c057fc4(void)
{
    TcArgs args = {{0, 0, 0, 0}, {0}};
    u32 a;
    u32 b;

    a = rd32(0x8c0fcefc);
    if (a != 0) {
        b = rd32(0x8c0fcef8);
        if (b != 0) {
            args.r[0] = b;
            if (rd32(0x8c0a7788) == 2) {
                (void)tc_call(0x8c058d26, &args);
            }
            (void)tc_call(0x8c04f102, &args);
            wr32(0x8c0fcef8, 0);
        }
        wr32(0x8c0fcefc, 0);
    }
}
