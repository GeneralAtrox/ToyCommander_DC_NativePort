#include "tc_rt.h"

void fn_8c038542(void)
{
    u32 base;
    u32 node;
    u32 tbl;
    u32 field;
    TcArgs args = {0};

    base = rd32(0x8c0c78a0);
    if (rd32(base + 560) == 0) {
        return;
    }
    node = rd32(base + 552);
    while (node != 0) {
        tbl = rd32(node + 268);
        field = rd32(node + 100);
        if (((field & 2) == 0) && ((field & 8) != 0)) {
            args.r[0] = node;
            args.r[1] = field;
            tc_call(0x8c0383a0, &args);
        }
        node = rd32(tbl + 308);
    }
}
