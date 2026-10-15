#include "tc_rt.h"

void fn_8c04bf2c(void)
{
    u32 r6 = 0x8c0da3b4;
    s32 r5 = 128;

    while (r5 > 0) {
        u32 r4 = r6;
        u16 v = rd16(r4 + 8);

        r5 = r5 - 1;
        if (v == 2) {
            wr16(r4 + 8, (u16)1);
        }
        r6 = r6 + 156;
    }
}
