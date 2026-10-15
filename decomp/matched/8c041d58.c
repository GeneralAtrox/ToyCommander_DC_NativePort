#include "tc_rt.h"

/* The words at @(0,sp)..@(28,sp) when a call is made: the callee's stack arguments, s[0] = @(0,sp). */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c041d58(u32 param_2, u32 param_3, u32 param_r4)
{
    TcArgs args;
    u32 r15;
    u32 r13;
    u32 r0;
    u32 r1;
    s32 fpul;
    f32 fr2;
    f32 fr3;
    f32 fr4;

    /* mov.l r13,@-r15 / sts.l PR,@-r15 / add #-0xc,r15: r15 = 0x8cffe000 - 0x14 from here on.
     * The saved r13 (r15+16) and PR (r15+12) words hold caller values this function does not receive,
     * so they are not written here. */
    r15 = 0x8cffe000u - 0x14u;

    /* mov.l r5,@(8,r15) / mov.l r6,@r15 */
    wr32(r15 + 8, param_2);
    wr32(r15, param_3);

    /* mov.l @r2,r3 / tst r3,r3 / bf: nonzero global skips everything */
    if (rd32(0x8c0a7304) != 0) {
        return;
    }

    /* bsr 0x8c041cd8, argument r4 */
    args.r[0] = param_r4;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    r0 = tc_call(0x8c041cd8, &args);
    if (r0 != 0) {
        r13 = param_3;
    } else {
        r13 = 0;
    }

    /* jsr 0x8c068220, no compared arguments; mov r0,r1 keeps its result for the next call */
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    r1 = tc_call(0x8c068220, &args);

    /* jsr 0x8c067dc0: r0 = 0x64 (delay slot), r1 = result of 8c068220; r2/r3 hold the two targets */
    args.r[0] = 0;
    args.r[1] = 0;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    args.rlo[0] = 0x64;
    args.rlo[1] = r1;
    args.rlo[2] = 0x8c068220;
    args.rlo[3] = 0x8c067dc0;
    r0 = tc_call(0x8c067dc0, &args);

    /* lds r0,FPUL */
    fpul = (s32)r0;

    /* mova 0x8c041dd4 / fmov.s: fr2 = float constant */
    fr2 = rdf32(0x8c041dd4);

    /* float FPUL,fr3 / fmul fr2,fr3 / fmov fr3 to @(4,r15) (read back below as fr4) */
    fr3 = (f32)fpul;
    fr3 = fr3 * fr2;
    wrf32(r15 + 4, fr3);
    fr4 = fr3;

    /* mov.l r13,@r15 */
    wr32(r15, r13);

    /* jsr 0x8c040ff2, argument r4 = param_2 */
    args.r[0] = param_2;
    args.r[1] = param_2;
    args.r[2] = param_3;
    args.r[3] = 0;
    args.fr[0] = 0.0f;
    r0 = tc_call(0x8c040ff2, &args);

    /* mov #1,r2 / mov.l r2,@-r15: push stack argument s0, so r15 = r15 - 4 at the call */
    wr32(r15 - 4, 1);

    /* jsr 0x8c04ba3a: r4 = result of 8c040ff2, r5 = r13 (delay slot @(4,r15)), r6 = r7 = 0, fr4 = product */
    args.r[0] = r0;
    args.r[1] = r13;
    args.r[2] = 0;
    args.r[3] = 0;
    args.fr[0] = fr4;
    set_stack_args(&args, r15 - 4);
    (void)tc_call(0x8c04ba3a, &args);
}
