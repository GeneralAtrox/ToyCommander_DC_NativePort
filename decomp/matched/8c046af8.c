#include "tc_rt.h"

void fn_8c046af8(void)
{
    TcArgs args = {0};
    u32 base;
    u32 cur;
    s32 count;

    base = rd32(0x8c0c78a0u);
    cur = rd32(base + 0x158u);
    count = (s32)rd32(base + 0x154u);
    if (count > 0) {
        do {
            args.r[0] = cur + 4u;
            (void)tc_call(0x8c044156u, &args);
            count = count - 1;
            cur = cur + 100u;
        } while (count > 0);
    }
}
