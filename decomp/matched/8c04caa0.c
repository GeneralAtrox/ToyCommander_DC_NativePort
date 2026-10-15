#include "tc_rt.h"

static void set_args(TcArgs *args, u32 r4, u32 r5, u32 r6, u32 r7, u32 sp)
{
    u32 k;

    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = r6;
    args->r[3] = r7;
    for (k = 0; k < 8; k++) {
        args->fr[k] = 0.0f;
        args->s[k] = rd32(sp + 4 * k);
    }
}

u32 fn_8c04caa0(u32 param_r4)
{
    TcArgs args;
    u32 sp = 0x8cffe000u;
    u32 g = 0x8c0df504u;
    u32 len;
    u32 idx;
    u8 ch;

    /* mov.l r13,@-r15 and sts.l PR,@-r15 save the caller's r13 and PR; their values are not visible here. */
    sp = sp - 8u - 260u;
    sp -= 4u;
    wr32(sp, 0u);

    set_args(&args, param_r4, sp + 260u, sp + 4u, 0u, sp);
    (void)tc_call(0x8c04cc28u, &args);

    sp -= 4u;
    wr32(sp, 0u);

    set_args(&args, g, sp + 264u, sp + 8u, 0u, sp);
    (void)tc_call(0x8c04ce18u, &args);

    sp += 8u;

    if (rd8(g) != 0) {
        set_args(&args, g, 0u, 0u, 0u, sp);
        len = tc_call(0x8c068320u, &args);
        idx = len - 1u;
        ch = rd8(g + idx);
        if (ch != 0x5c && ch != 0x3a && ch != 0x2f) {
            wr8(g + idx + 1u, (u8)0x5c);
            wr8(g + idx + 2u, (u8)0);
        }
    }

    return g;
}
