#include "tc_rt.h"

s32 fn_8c04b2d8(void)
{
    u32 r4 = 0x8c0da3b4u;
    u32 r5 = 0x9cu;
    u32 r6 = 0u;
    u32 r7 = 0x8c0da3b4u + 0x4e00u;

    while (r4 < r7) {
        if (rd16(r4 + 8u) != 0u) {
            r6 = r6 + 1u;
        }
        r4 = r4 + r5;

        if (rd16(r4 + 8u) != 0u) {
            r6 = r6 + 1u;
        }
        r4 = r4 + r5;

        if (rd16(r4 + 8u) != 0u) {
            r6 = r6 + 1u;
        }
        r4 = r4 + r5;

        if (rd16(r4 + 8u) != 0u) {
            r6 = r6 + 1u;
        }
        r4 = r4 + r5;
    }

    return (s32)r6;
}
