#include "tc_rt.h"

void fn_8c037068(u32 param_1)
{
    u32 g;
    u32 it;
    u32 next;
    u32 kind;
    TcArgs args = {0};

    g = rd32(0x8c0c78a0);
    if (rd32(g + 0x23c) == 0) {
        return;
    }
    it = rd32(g + 0x234);
    while (it != 0) {
        if ((rd32(it + 0x64) & 2) == 0 && (rd32(rd32(it + 0x108) + 0x114) & 4) == 0) {
            kind = rd32(rd32(it + 0x100));
            if (kind == 10) {
                args.r[0] = it;
                args.r[1] = param_1;
                (void)tc_call(0x8c036ad0, &args);
            } else if (kind == 11) {
                args.r[0] = it;
                args.r[1] = param_1;
                (void)tc_call(0x8c036bf0, &args);
            } else if (kind == 12) {
                args.r[0] = it;
                args.r[1] = param_1;
                (void)tc_call(0x8c036d64, &args);
            }
        }
        next = rd32(it + 0x10c);
        it = rd32(next + 0x2bc);
    }
}
