#include "tc_rt.h"

/* Zero every field of a call record (no FPU or argument registers are set by this function's calls). */
static void clear_args(TcArgs *a)
{
    u32 i;

    for (i = 0; i < 4; i++) {
        a->r[i] = 0u;
        a->rlo[i] = 0u;
    }
    for (i = 0; i < 8; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0u;
    }
}

/* Stack-argument words s[0..7] = @(0,r15)..@(28,r15) at the time of the call. */
static void set_stack_words(TcArgs *a, u32 sp)
{
    a->s[0] = rd32(sp + 0u);
    a->s[1] = rd32(sp + 4u);
    a->s[2] = rd32(sp + 8u);
    a->s[3] = rd32(sp + 12u);
    a->s[4] = rd32(sp + 16u);
    a->s[5] = rd32(sp + 20u);
    a->s[6] = rd32(sp + 24u);
    a->s[7] = rd32(sp + 28u);
}

u32 fn_8c0734a0(void)
{
    TcArgs a;
    u32 sp;
    u32 val;
    u32 t;
    u32 r0v;
    u32 r1v;
    u32 r2v;
    u32 r3v;

    /* entry: mov.l r13,@-r15; mov.l r12,@-r15; sts.l PR,@-r15; add #-0xc,r15 */
    sp = 0x8cffe000u;
    sp = sp - 4u;
    wr32(sp, 0u);
    sp = sp - 4u;
    wr32(sp, 0u);
    sp = sp - 4u;
    wr32(sp, 0u);
    sp = sp - 12u;

    /* *A = 0 */
    wr32(0x8c11122cu, 0u);

    /* call 0x8c087df4 with r4 = r15 */
    clear_args(&a);
    a.r[0] = sp;
    set_stack_words(&a, sp);
    val = tc_call(0x8c087df4u, &a);

    if (val == 0u) {
        /* mov.l @r15,r2; push r2; push format */
        val = rd32(sp);
        sp = sp - 4u;
        wr32(sp, val);
        sp = sp - 4u;
        wr32(sp, 0x8c0a2710u);

        /* call 0x8c06829c with r4 = A*0x68 + B, stack arg s0 = format */
        t = rd32(0x8c11122cu);
        clear_args(&a);
        a.r[0] = (t * 0x68u) + 0x8c110e1cu;
        set_stack_words(&a, sp);
        (void)tc_call(0x8c06829cu, &a);
        sp = sp + 8u;

        /* call 0x8c067e88 with r0 = B + A*0x68 + 0x32, r1 = B + A*0x68 */
        t = rd32(0x8c11122cu);
        r3v = (t * 0x68u) + 0x8c110e1cu;
        r1v = r3v;
        r2v = rd32(0x8c11122cu);
        r0v = (r2v * 0x68u) + 0x8c110e1cu;
        clear_args(&a);
        a.rlo[0] = r0v + 0x32u;
        a.rlo[1] = r1v;
        a.rlo[2] = r2v;
        a.rlo[3] = 0x8c067e88u;
        set_stack_words(&a, sp);
        (void)tc_call(0x8c067e88u, &a);

        /* *(u32 *)(B + A*0x68 + 0x64) = 2 */
        r2v = rd32(0x8c11122cu);
        r1v = (r2v * 0x68u) + 0x8c110e1cu;
        wr32(r1v + 0x64u, 2u);

        /* *A = *A + 1 */
        t = rd32(0x8c11122cu);
        wr32(0x8c11122cu, t + 1u);
    }

    /* return *A */
    return rd32(0x8c11122cu);
}
