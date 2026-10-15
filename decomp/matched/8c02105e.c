#include "tc_rt.h"

void fn_8c02105e(s32 param_1)
{
    s32 p;
    u32 e;
    u32 iv;
    u32 src;
    u32 dst;
    u32 a;
    u32 b;
    u32 off;

    p = param_1;
    if (p == 0) {
        return;
    }
    if (p == -1) {
        p = (s32)rd32(0x8c0a72bc);
    }
    e = rd32(rd32(0x8c0c78a0) + 456u);
    e = rd32(e + (((u32)p - 1u) << 2));
    iv = e + 596u;
    if ((rd32(iv + 4u) & 1u) == 0u) {
        return;
    }
    src = rd32(iv + 0x20u);
    if (src == 0u) {
        return;
    }
    dst = rd32(e + 0x108u);
    for (off = 0u; off < 0x30u; off += 8u) {
        a = rd32(src + off + 4u);
        b = rd32(src + off);
        wr32(dst + off, b);
        wr32(dst + off + 4u, a);
    }
}
