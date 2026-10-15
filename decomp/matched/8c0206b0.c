#include "tc_rt.h"

static void copy_block(u32 dst, u32 src)
{
    u32 off;
    for (off = 0; off < 0x30; off += 8) {
        u32 lo = rd32(src + off);
        u32 hi = rd32(src + off + 4);
        wr32(dst + off, lo);
        wr32(dst + off + 4, hi);
    }
}

void fn_8c0206b0(s32 param_1, s32 param_2)
{
    TcArgs args;
    u32 x;
    u32 dst;
    u32 saved;
    u32 flag;

    wr32(0x8cffdfec, (u32)param_2);
    if (param_1 == 0) {
        return;
    }
    if (param_2 == 0) {
        return;
    }

    dst = (u32)param_1;
    if (param_1 == -1) {
        dst = rd32(0x8c0a72bc);
    }
    x = rd32(rd32(rd32(0x8c0c78a0) + 0x1c8) + ((dst - 1) << 2));
    if ((s32)rd32(rd32(x + 0x100)) < 2) {
        return;
    }

    args.r[0] = (u32)param_2;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    saved = tc_call(0x8c018bd0, &args);

    dst = rd32(x + 0x108);
    if ((s32)rd32(rd32(x + 0x100)) >= 5) {
        flag = rd32(dst + 0x30) & 1;
        if (flag != 0) {
            args.r[0] = dst;
            args.r[1] = 0;
            (void)tc_call(0x8c01ea4a, &args);
        }
        copy_block(dst, saved);
        if (flag != 0) {
            args.r[0] = dst;
            args.r[1] = 1;
            (void)tc_call(0x8c01ea4a, &args);
        }
    } else {
        copy_block(dst, saved);
    }

    wr32(x + 0x68, rd32(x + 0x68) | 0x10);
    args.r[0] = x + 0xa4;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    (void)tc_call(0x8c04472a, &args);
}
