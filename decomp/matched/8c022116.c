#include "tc_rt.h"

static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c022116(s32 param_1, s32 param_2, s32 param_3, u32 param_4, s32 param_5)
{
    u32 frame = 0x8cffe000u - 0x3cu;
    s32 r11 = param_3;
    u32 base;
    u32 iVar3;
    u32 uVar2;
    u32 X;
    u32 Y;
    u32 ret;
    TcArgs args = {0};

    if (param_1 == 0) {
        return;
    }
    if (param_1 == -1) {
        param_1 = (s32)rd32(0x8c0a72bcu);
    }
    base = rd32(0x8c0c78a0u);
    iVar3 = rd32(rd32(base + 456u) + ((u32)(param_1 - 1) << 2));
    if ((s32)rd32(rd32(iVar3 + 256u)) < 5) {
        return;
    }
    if ((rd32(iVar3 + 100u) & 2u) != 0) {
        return;
    }
    if (r11 < 1 || r11 > 3) {
        r11 = 1;
    }
    if (param_2 == 0) {
        return;
    }

    wr32(frame + 4u, (u32)param_2);
    Y = rd32(base + 396u);
    wr32(frame + 8u, Y);
    X = rd32(Y + ((u32)(param_2 - 1) << 2));
    wr32(frame + 0u, X);
    wr32(frame + 0x24u, X);
    wr32(frame + 0x1cu, (u32)r11);
    wr32(frame + 0x20u, 1u);

    args.r[0] = X;
    args.r[1] = (u32)param_2;
    args.r[2] = base;
    args.r[3] = param_4;
    fill_stack_args(&args, frame);
    ret = tc_call(0x8c0393dcu, &args);

    if (ret == 1u) {
        args.r[0] = iVar3;
        args.r[1] = param_4;
        args.r[2] = frame + 0xcu;
        args.r[3] = param_4;
        fill_stack_args(&args, frame);
        (void)tc_call(0x8c018860u, &args);
        return;
    }

    if (param_5 != 0 && r11 > 1) {
        uVar2 = rd32(rd32(base + 456u) + ((u32)(param_5 - 1) << 2));
    } else {
        uVar2 = 0u;
    }
    wr32(frame - 4u, 1u);
    args.r[0] = iVar3;
    args.r[1] = param_4;
    args.r[2] = frame + 0xcu;
    args.r[3] = uVar2;
    fill_stack_args(&args, frame - 4u);
    (void)tc_call(0x8c016980u, &args);
}
