#include "tc_rt.h"

void fn_8c016d78(void)
{
    u32 base;
    u32 tmp;
    u32 p;
    s32 count;

    base = rd32(0x8c0c78a0);
    wr32(base + 252, 0);
    wr32(base + 256, 0);
    wr32(base + 240, 0);
    tmp = rd32(base + 236);
    wr32(base + 244, tmp);
    p = rd32(base + 236);
    count = (s32)rd32(base + 248);
    if (count > 0) {
        do {
            count = count - 1;
            wr32(p + 436, 0);
            wr32(p + 580, 0);
            p = p + 584;
        } while (count > 0);
    }
}
