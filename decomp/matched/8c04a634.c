#include "tc_rt.h"

u32 fn_8c04a634(void)
{
    u32 r4 = 0;

    while (r4 < 0x40) {
        if (rd8(0x8c0d9068u + r4) != 0) {
            return 0;
        }
        r4 = r4 + 1;
    }
    return 1;
}
