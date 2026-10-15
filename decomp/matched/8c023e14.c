#include "tc_rt.h"

/* Calls target with r4 = a0 and r5 = a1. The callee's r0 is not used. */
static void call_2args(u32 target, u32 a0, u32 a1)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    args.r[0] = a0;
    args.r[1] = a1;
    (void)tc_call(target, &args);
}

/* Calls target with r4 = a0 and returns the callee's r0. */
static u32 call_1arg(u32 target, u32 a0)
{
    TcArgs args = {{0, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}};
    args.r[0] = a0;
    return tc_call(target, &args);
}

void fn_8c023e14(s32 param_1, s32 param_2)
{
    u32 r13;
    u32 r12;
    u32 r11;
    u32 r0;
    u32 dst;

    if (param_1 <= 0) {
        return;
    }
    r13 = (u32)param_1;
    r12 = 0x8c0cd3b4u;
    r11 = 0x8c0cd364u;

    switch (param_2) {
    case 5:
        call_2args(0x8c022634u, 0x8c0cd33cu, r13);
        return;
    case 8:
        return;
    case 9:
        call_2args(0x8c022634u, 0x8c0cd350u, r13);
        return;
    case 10:
        call_2args(0x8c022634u, r11, r13);
        return;
    case 11:
        call_2args(0x8c022634u, r11 + 0x14u, r13);
        return;
    case 12:
        call_2args(0x8c022634u, r11 + 0x28u, r13);
        return;
    case 13:
        call_2args(0x8c022634u, r11 + 0x3cu, r13);
        return;
    case 0x35:
        r0 = call_1arg(0x8c040e98u, r13);
        wr32(0x8c0d2224u, r0);
        return;
    case 0x36: {
        u32 blk = 0x8c0cef6cu;
        u32 src = 0x8c0a782cu;
        u32 v0;
        u32 v1;
        u32 v2;
        u32 v3;

        call_2args(0x8c022634u, blk, r13);
        r0 = call_1arg(0x8c040e98u, r13);
        wr32(blk + 0x10u, r0);
        if (r0 == 0) {
            return;
        }
        v0 = rd32(src);
        v1 = rd32(src + 0x4u);
        wr32(blk, v0);
        wr32(blk + 0x4u, v1);
        v2 = rd32(src + 0x8u);
        v3 = rd32(src + 0xcu);
        wr32(blk + 0x8u, v2);
        wr32(blk + 0xcu, v3);
        wr8(blk, (u8)(rd8(blk) & 0xfbu));
        wr8(blk + 0xau, (u8)(rd8(blk + 0xau) & 0xefu));
        wr8(blk + 0xau, (u8)(rd8(blk + 0xau) & 0xfbu));
        wr8(blk + 0xau, (u8)(rd8(blk + 0xau) & 0xfdu));
        wr8(blk + 0xau, (u8)(rd8(blk + 0xau) & 0xfeu));
        wr8(blk + 0x9u, (u8)(rd8(blk + 0x9u) & 0x7fu));
        wr8(blk + 0x7u, (u8)((rd8(blk + 0x7u) & 0xe7u) | 0x8u));
        wr8(blk, (u8)(rd8(blk) | 0x8u));
        wr32(blk + 0xcu, rd32(blk + 0x10u));
        wr8(blk + 0xau, (u8)(rd8(blk + 0xau) | 0x8u));
        return;
    }
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
        dst = 0x8c0d0c98u + (u32)(param_2 - 0x72) * 4u;
        r0 = call_1arg(0x8c040e98u, r13);
        wr32(dst, r0);
        return;
    case 0x7f:
        call_2args(0x8c022634u, 0x8c0d02acu, r13);
        return;
    case 0x81:
        r0 = call_1arg(0x8c040e98u, r13);
        wr32(0x8c0d2208u, r0);
        return;
    case 0x88:
        call_2args(0x8c022634u, 0x8c0d20acu, r13);
        return;
    case 0x89:
        call_2args(0x8c022634u, r12, r13);
        return;
    case 0x8a:
        call_2args(0x8c022634u, r12 + 0x14u, r13);
        return;
    case 0x8b:
        call_2args(0x8c022634u, r12 + 0x28u, r13);
        return;
    case 0x8c:
        call_2args(0x8c022634u, r12 + 0x3cu, r13);
        return;
    case 0x8d:
        call_2args(0x8c022634u, r12 + 0x50u, r13);
        return;
    default:
        return;
    }
}
