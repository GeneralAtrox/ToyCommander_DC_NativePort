#include "tc_rt.h"

/* Fills the callee's stack argument words s[0..7] from the guest stack at sp (the words at @(0,r15)..@(28,r15)). */
static void fill_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c018ec8(void)
{
    TcArgs args1 = {0};
    TcArgs args2 = {0};
    TcArgs args3 = {0};
    u32 p;
    u32 ftrc_a;
    u32 ftrc_b;
    f32 zero;

    /* mov.l r13,@-r15 and sts.l PR,@-r15: the caller's r13 and PR are not visible to this code. */
    wr32(0x8cffdffc, 0);
    wr32(0x8cffdff8, 0);

    /* fr3 = [0x8c018f7c] stored at P+0x70; fr3 = [0x8c018f80] stored at P+0x6c, P = [0x8c0c78a0]. */
    p = rd32(0x8c0c78a0);
    wrf32(p + 0x70, rdf32(0x8c018f7c));
    p = rd32(0x8c0c78a0);
    wrf32(p + 0x6c, rdf32(0x8c018f80));

    /* mov.w literal (9000) -> r3; mov.l r3,@-r15 */
    wr32(0x8cffdff4, 9000);

    /* fr3 = [0x8c0fc434]; ftrc fr3,FPUL; sts FPUL,r2; mov.l r2,@-r15 */
    ftrc_a = (u32)sh4_ftrc(rdf32(0x8c0fc434));
    wr32(0x8cffdff0, ftrc_a);

    /* fr6 = [P+0x6c]; fr3 = [0x8c0fc430]; ftrc fr3,FPUL; fr5 = [P+0x70]; fr4 = [0x8c0a4120] */
    p = rd32(0x8c0c78a0);
    args1.fr[2] = rdf32(p + 0x6c);
    ftrc_b = (u32)sh4_ftrc(rdf32(0x8c0fc430));
    args1.fr[1] = rdf32(p + 0x70);
    args1.fr[0] = rdf32(0x8c0a4120);

    /* r4 = P+0x14, r5 = 0, r6 = 0, r7 = ftrc result; stack at 0x8cffdff0: s0 = ftrc_a, s1 = 9000 */
    p = rd32(0x8c0c78a0);
    args1.r[0] = p + 0x14;
    args1.r[1] = 0;
    args1.r[2] = 0;
    args1.r[3] = ftrc_b;
    fill_stack_args(&args1, 0x8cffdff0);
    tc_call(0x8c061070, &args1);

    /* add #8,r15: the stack pointer is back at 0x8cffdff8. */
    p = rd32(0x8c0c78a0);
    args2.r[0] = p + 0x14;
    fill_stack_args(&args2, 0x8cffdff8);
    tc_call(0x8c060f04, &args2);

    /* r4 = 0x8c0c78a4, r5 = 16384 (mov.w literal). */
    args3.r[0] = 0x8c0c78a4;
    args3.r[1] = 16384;
    fill_stack_args(&args3, 0x8cffdff8);
    tc_call(0x8c062ca0, &args3);

    /* fldi0 fr4; fr5 = [0x8c018fa0]; fr6 = fr4; stores at 0x8c0c78d0, 0x8c0c78cc (pre-decrement), 0x8c0c78c8. */
    zero = 0.0f;
    wrf32(0x8c0c78d0, zero);
    wrf32(0x8c0c78cc, rdf32(0x8c018fa0));
    wrf32(0x8c0c78c8, zero);
}
