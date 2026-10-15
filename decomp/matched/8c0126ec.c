#include "tc_rt.h"

/* Calls a callee with r4..r7 set, filling the stack words s[0..7] from the frame at sp. */
static u32 call_r(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs args;
    u32 k;

    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.r[3] = r7;
    for (k = 0; k < 8; k++) {
        args.fr[k] = 0.0f;
        args.s[k] = rd32(sp + 4 * k);
    }
    return tc_call(target, &args);
}

/* Wraps a difference into the range (-32768, 32768] by adding or subtracting 65536. */
static u32 wrap_delta(s32 d)
{
    if (d > 32768) {
        d -= 65536;
    } else if (d < -32768) {
        d += 65536;
    }
    return (u32)d;
}

void fn_8c0126ec(u32 param_1, u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    /* r15 after sts.l PR,@-r15 and add #-0x44,r15 */
    u32 sp = 0x8cffe000u - 0x48u;
    u32 d;

    wr32(sp + 0x14, param_1);
    wr32(sp + 0x10, param_2);
    wr32(sp + 0x18, param_3);
    wr32(sp + 0x1c, param_4);

    call_r(0x8c062310u, sp, sp + 0x20, param_4, param_3, param_4);

    call_r(0x8c012664u, sp, sp + 0x8, sp + 0xc, rd32(sp + 0x48), sp + 0x20);

    call_r(0x8c012664u, sp, sp, sp + 0x4, rd32(sp + 0x18), sp + 0x20);

    if (rd32(sp + 0x14) != 0) {
        d = rd32(sp) - rd32(sp + 0x8);
        wr32(rd32(sp + 0x14), wrap_delta((s32)d));
    }

    if (rd32(sp + 0x10) != 0) {
        d = rd32(sp + 0x4) - rd32(sp + 0xc);
        wr32(rd32(sp + 0x10), wrap_delta((s32)d));
    }

    (void)param_5;
}
