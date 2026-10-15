#include "tc_rt.h"

s32 fn_8c04a860(void)
{
    u32 r4 = 0;
    u32 r5 = 0x8c0d99a8u;
    u32 r6 = 0;
    u32 r7 = 0xffffffffu;
    u32 r3;
    u32 diff;

    while (r4 < 0x40u) {
        if (rd8(0x8c0d9068u + r4) == 0) {
            return (s32)r4;
        }
        r3 = rd8(r5 + 0x21u);
        if (r3 != 0) {
            r3 = rd32(r5);
            diff = rd32(0x8c0a731cu) - r3;
            if (diff > r6) {
                r7 = r4;
                r6 = diff;
            }
        }
        r5 += 0x24u;
        r4 += 1u;
    }
    return (s32)r7;
}
