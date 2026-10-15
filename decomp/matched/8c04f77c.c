#include "tc_rt.h"

u32 fn_8c04f77c(u32 param_1)
{
    u32 p = param_1;
    u8 b = rd8(p);

    while (b != 0) {
        u8 c = rd8(p);
        u8 flags = rd8(0x8c0a281cu + (u32)c);
        u8 out = c;

        if ((flags & 2) != 0) {
            out = (u8)(c - 0x20);
        }
        wr8(p, out);
        p = p + 1;
        b = rd8(p);
    }
    return param_1;
}
