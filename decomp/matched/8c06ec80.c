#include "tc_rt.h"

/* Fill the callee stack-argument words s[0..7] from the guest stack at sp. */
static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

u32 fn_8c06ec80(u32 param_1, u32 param_2)
{
    TcArgs a = {0};
    u32 sp = 0x8cffdfec; /* r15 after the prologue (0x8cffe000 - 20) */
    u32 r13 = param_1;
    u32 r12 = 0;
    u32 r0 = 0;
    u32 r2 = 0;
    u32 r6 = 0;
    u32 product = 0;

    /* 8c06ec88..8c06ec8e: r13 = r4; mov.l r5,@r15 (delay slot, always executed) */
    wr32(sp, param_2);
    if (r13 == 0) {
        goto L_ret0;
    }

    /* 8c06ec90 */
    if (rd32(r13 + 0xc) == 0) {
        goto L_ret0;
    }

    /* 8c06ec96 */
    if ((s32)rd32(r13 + 8) < (s32)rd32(r13)) {
        goto L_ecd8;
    }

    /* 8c06ec9e: call 8c04f0cc(([r13]+1) * [r13+4]) */
    a.r[0] = (rd32(r13) + 1) * rd32(r13 + 4);
    a.r[1] = param_2;
    r12 = rd32(r13 + 0xc);
    fill_stack_args(&a, sp);
    r0 = tc_call(0x8c04f0cc, &a);
    wr32(r13 + 0xc, r0);
    if (r0 == 0) {
        /* 8c06ecd6 */
        wr32(r13 + 0xc, r12);
        goto L_ecd8;
    }

    /* 8c06ecb6: call 8c04efa8(r0, r12, [r13+4]*[r13]) */
    product = rd32(r13 + 4) * rd32(r13);
    a.r[0] = r0;
    a.r[1] = r12;
    a.r[2] = product;
    fill_stack_args(&a, sp);
    tc_call(0x8c04efa8, &a);

    /* 8c06ecc6: [r13] = [r13] + 1; call 8c04f102(r12) */
    wr32(r13, rd32(r13) + 1);
    a.r[0] = r12;
    a.r[1] = r12;
    a.r[2] = product;
    fill_stack_args(&a, sp);
    tc_call(0x8c04f102, &a);
    goto L_ecd8;

L_ecd8:
    /* 8c06ecd8 */
    if ((s32)rd32(r13 + 8) >= (s32)rd32(r13)) {
        goto L_ret0;
    }

    /* 8c06ece0: r6 = [r13+4]; [sp+4] = r6; call 8c04efa8([r13+8]*r6 + [r13+0xc], param_2, r6) */
    r6 = rd32(r13 + 4);
    wr32(sp + 4, r6);
    product = rd32(r13 + 8) * r6;
    r2 = rd32(r13 + 0xc);
    a.r[0] = product + r2;
    a.r[1] = param_2;
    a.r[2] = r6;
    fill_stack_args(&a, sp);
    tc_call(0x8c04efa8, &a);

    /* 8c06ed06..: [r13+8] = [r13+8] + 1; return 1 */
    wr32(r13 + 8, rd32(r13 + 8) + 1);
    return 1;

L_ret0:
    /* 8c06ed00 */
    return 0;
}
