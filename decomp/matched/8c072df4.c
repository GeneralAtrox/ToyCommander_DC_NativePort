#include "tc_rt.h"

static u32 call4(u32 sp, u32 target, u32 a0, u32 a1, u32 a2, u32 a3)
{
    TcArgs args;
    u32 i;

    args.r[0] = a0;
    args.r[1] = a1;
    args.r[2] = a2;
    args.r[3] = a3;
    for (i = 0; i < 8u; i++) {
        args.fr[i] = 0.0f;
        args.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0; i < 4u; i++) {
        args.rlo[i] = 0u;
    }
    return tc_call(target, &args);
}

void fn_8c072df4(u32 param_1, s32 param_2, s32 param_3)
{
    u32 sp;
    u32 r8, r9, r10, r11, r12, r13;
    u32 l0, l4, res, vv, tw, old8;
    s32 s8;
    u32 a1, a2, a3, a4, a5;

    sp = 0x8cffdfc8u;
    a1 = 0x8c0fc39cu;
    a2 = 0x8c0fc390u;
    a3 = 0x8c0fc3f0u;
    a4 = 0x8c1127e4u;
    a5 = 0x8c0fc394u;

    /* prologue: save r13..r8 and PR */
    wr32(0x8cffdffcu, sh4_r(13));
    wr32(0x8cffdff8u, sh4_r(12));
    wr32(0x8cffdff4u, sh4_r(11));
    wr32(0x8cffdff0u, sh4_r(10));
    wr32(0x8cffdfecu, sh4_r(9));
    wr32(0x8cffdfe8u, sh4_r(8));
    wr32(0x8cffdfe4u, 0u);

    l0 = rd32(a1) + 4u;
    wr32(sp, l0);
    wr32(sp + 8u, 0u);
    wr32(sp + 12u, 0u);
    r12 = param_1;
    r8 = ((u32)rd16(r12) << 4) + rd32(a2);
    r12 += 4u;
    r9 = ((u32)rd16(r12) << 4) + rd32(a2);
    wr32(sp + 4u, 1u);
    r11 = (u32)param_2 + 8u;
    r10 = (u32)param_3 - 2u;
    goto L_f6a;

L_f6a:
    if ((s32)r10 > 0) {
        goto L_e3c;
    }
    goto L_f72;

L_e3c:
    l0 = rd32(sp);
    r13 = r8;
    r8 = r9;
    r12 += 4u;
    l0 += 4u;
    wr32(sp, l0);
    r11 += 8u;
    l4 = rd32(sp + 4u) ^ 1u;
    wr32(sp + 4u, l4);
    r9 = ((u32)rd16(r12) << 4) + rd32(a2);
    s8 = (s32)rd32(sp + 8u) >> 1;
    wr32(sp + 8u, (u32)s8);
    res = call4(sp, rd32(a3), l4, r13, r8, r9);
    if (res != 0u) {
        goto L_f68;
    }
    if (rd32(sp + 8u) != 0u) {
        goto L_ea8;
    }
    vv = (u32)rd16(r12 - 6u);
    tw = (vv * 3u) << 2;
    (void)call4(sp, rd32(a4), sp + 0x14u, r11 - 16u, rd32(a5) + tw, 0u);
    wr32(sp + 0x10u, rd32(rd32(sp) - 8u));

L_ea8:
    (void)call4(sp, 0x8c0583d2u, r13, sp + 0xcu, 0u, 0u);
    vv = (u32)rd16(r12 - 2u);
    tw = (vv * 3u) << 2;
    (void)call4(sp, rd32(a4), sp + 0x14u, r11 - 8u, rd32(a5) + tw, 0u);
    wr32(sp + 0x10u, rd32(rd32(sp) - 4u));
    (void)call4(sp, 0x8c0583d2u, r8, sp + 0xcu, 0u, 0u);
    wr32(sp + 8u, 2u);

L_eec:
    vv = (u32)rd16(r12 + 2u);
    tw = (vv * 3u) << 2;
    (void)call4(sp, rd32(a4), sp + 0x14u, r11, rd32(a5) + tw, 0u);
    wr32(sp + 0x10u, rd32(rd32(sp)));
    (void)call4(sp, 0x8c0583d2u, r9, sp + 0xcu, 0u, 0u);
    r10 -= 1u;
    if (r10 != 0u) {
        goto L_f2c;
    }
    wr32(sh4_r(14) - 0x20u, 0xf0000000u);
    goto L_f72;

L_f2c:
    old8 = r8;
    r12 += 4u;
    l0 = rd32(sp);
    r8 = r9;
    wr32(sp, l0 + 4u);
    r11 += 8u;
    l4 = rd32(sp + 4u) ^ 1u;
    wr32(sp + 4u, l4);
    r9 = ((u32)rd16(r12) << 4) + rd32(a2);
    res = call4(sp, rd32(a3), l4, old8, r8, r9);
    if (res == 0u) {
        goto L_eec;
    }
    wr32(sh4_r(14) - 0x20u, 0xf0000000u);

L_f68:
    r10 -= 1u;
    goto L_f6a;

L_f72:
    wr32(a1, rd32(sp) + 4u);
    return;
}
