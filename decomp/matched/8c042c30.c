#include "tc_rt.h"

/* Copies 12 words (48 bytes) from src to dst, two words at a time, as the original does. */
static void copy48(u32 dst, u32 src)
{
    u32 i;
    u32 w0;
    u32 w1;

    for (i = 0; i < 0x2c; i += 8) {
        w0 = rd32(src + i);
        w1 = rd32(src + i + 4);
        wr32(dst + i, w0);
        wr32(dst + i + 4, w1);
    }
}

void fn_8c042c30(s32 param_1, u32 param_2)
{
    u32 base = (u32)param_1;
    TcArgs args = {{0}, {0}, {0}};

    copy48(base + 0x54, base + 0x84);
    copy48(base + 0x84, base + 0xb4);
    copy48(base + 0xb4, base + 0xe4);
    copy48(base + 0xe4, param_2);

    args.r[0] = (u32)param_1;
    args.r[1] = param_2;
    tc_call(0x8c042920u, &args);
}
