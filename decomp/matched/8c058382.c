#include "tc_rt.h"

void fn_8c058382(s32 param_1, u32 param_2)
{
    u32 r14e;
    u32 p;
    u32 v4;
    u32 v8;
    u32 v12;
    u32 src;

    r14e = sh4_r(14);
    sh4_set_r(14, r14e + 0x20u);
    p = (u32)param_1 + 4u;
    wr32(r14e + 0x18u, param_2);
    v4 = rd32(p);
    v8 = rd32(p + 4u);
    v12 = rd32(p + 8u);
    wr32(r14e + 0xcu, v12);
    wr32(r14e + 0x8u, v8);
    wr32(r14e + 0x4u, v4);
    wr32(r14e, 0xe0000000u);
    /* pref @r14 (r14e) sends the 32-byte block at r14e. Only a store-queue address (0xe0000000..0xe3ffffff)
       is sent from the store queue; words 0x10, 0x14, 0x1c were never stored by the original, so the
       store queue still holds the block sent 0x40 bytes earlier. */
    if ((r14e >> 26) == 0x38u) {
        src = r14e - 0x40u;
        wr32(r14e + 0x10u, rd32(src + 0x10u));
        wr32(r14e + 0x14u, rd32(src + 0x14u));
        wr32(r14e + 0x1cu, rd32(src + 0x1cu));
    }
}
