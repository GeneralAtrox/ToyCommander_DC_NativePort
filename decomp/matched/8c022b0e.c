#include "tc_rt.h"

u32 fn_8c022b0e(void)
{
    u32 flags;
    s32 count;
    s32 n;
    u32 p;
    u32 maxv;
    u32 a;
    u32 b;

    flags = rd32(0x8c0a5a6c) | 1;
    wr32(0x8c0a5a6c, flags);
    count = (s32)rd32(0x8c0a5aac);
    if (count < 1) {
        return 1;
    }

    flags = rd32(0x8c0a5a6c);
    if ((flags & 8) == 0) {
        n = count;
        p = 0x8c0c892c;
        maxv = 0;
        while (n > 0) {
            if (rd32(p + 4) > maxv) {
                if (rd32(p + 0x20) != 3) {
                    maxv = rd32(p + 4);
                }
            }
            a = rd32(0x8c0a76c4);
            n = n - 1;
            wr32(p, a);
            p = p + 0x38;
        }

        if (maxv != 0) {
            a = rd32(0x8c0a76c4);
            wr32(0x8c0a5ab0, maxv + a);
            flags = rd32(0x8c0a5a6c) | 8;
            wr32(0x8c0a5a6c, flags);
            return 0;
        }
        return 1;
    }

    a = rd32(0x8c0a76c4);
    b = rd32(0x8c0a5ab0);
    if (a < b) {
        if (rd32(0x8c0a6194) == 0xffffffff) {
            return 0;
        }
        wr32(0x8c0a5a6c, rd32(0x8c0a5a6c) & 0xfffffff7);
        return 2;
    }
    wr32(0x8c0a5a6c, rd32(0x8c0a5a6c) & 0xfffffff7);
    return 1;
}
