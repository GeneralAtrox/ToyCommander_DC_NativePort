#include "tc_rt.h"

static void args_clear(TcArgs *a)
{
    u32 i;
    for (i = 0u; i < 4u; i++) {
        a->r[i] = 0u;
        a->rlo[i] = 0u;
    }
    for (i = 0u; i < 8u; i++) {
        a->fr[i] = 0.0f;
        a->s[i] = 0u;
    }
}

/* s[i] = word at @(4*i, r15) at the call; sp is r15 at the call */
static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0u; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

static void call_553fc(u32 sp, u32 r4)
{
    TcArgs a;
    args_clear(&a);
    a.r[0] = r4;
    fill_stack_args(&a, sp);
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c0553fcu, &a);
}

static void call_583a6(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a;
    args_clear(&a);
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    fill_stack_args(&a, sp);
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c0583a6u, &a);
}

static void call_512d0(u32 sp, u32 r4, f32 fr4, f32 fr5, f32 fr6, f32 fr7)
{
    TcArgs a;
    args_clear(&a);
    a.r[0] = r4;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    fill_stack_args(&a, sp);
    sh4_set_r(14, sh4_r(14));
    (void)tc_call(0x8c0512d0u, &a);
}

void fn_8c074c0c(u32 param_3, s32 param_4)
{
    u32 r13 = param_3;
    u32 r12 = (u32)param_4;
    u32 sp = 0x8cffe000u; /* r15 at entry */
    u32 r6;
    f32 fr1, fr2, fr3, fr4, fr5, fr6, fr7;

    /* prologue: mov.l r13,@-r15; r12; r11; r10; sts.l PR,@-r15; add #-0x2c,r15 */
    sp -= 4u;
    wr32(sp, sh4_r(13));
    sp -= 4u;
    wr32(sp, sh4_r(12));
    sp -= 4u;
    wr32(sp, sh4_r(11));
    sp -= 4u;
    wr32(sp, sh4_r(10));
    sp -= 4u;
    wr32(sp, 0u); /* saved PR: not readable here */
    sp -= 0x2cu;

    if (r13 != 0u) {
        if (rd32(r13 + 0x24u) != 0u) {
            /* big path, 8c074c2e */
            call_553fc(sp, r13 + 0x28u);

            fr3 = rdf32(r13 + 0x18u);
            fr2 = rdf32(r12 + 4u);
            fr2 = fr2 - fr3;
            fr3 = 1.0f;
            fr2 = fr2 + fr3;
            wrf32(sp + 8u, fr2);
            fr2 = rdf32(r13 + 0x1cu);
            fr1 = rdf32(r12 + 8u);
            fr1 = fr1 - fr2;
            fr1 = fr1 + fr3;
            wrf32(sp + 4u, fr1);
            fr3 = rdf32(r13 + 0x10u);
            fr2 = rdf32(sp + 8u);
            fr2 = fr2 + fr3;
            wrf32(sp + 0xcu, fr2);
            fr3 = rdf32(r13 + 0x14u);
            fr2 = rdf32(sp + 4u);
            fr2 = fr2 + fr3;
            wrf32(sp + 0x10u, fr2);
            fr3 = rdf32(r12 + 0xcu);
            wrf32(sp, fr3);
            fr4 = rdf32(r13 + 4u);
            fr3 = 0.0f;
            fr5 = rdf32(r13);
            r6 = rd32(r13 + 0x20u);
            wrf32(sp + 0x1cu, fr3);
            fr2 = rdf32(sp + 8u);
            wrf32(sp + 0x20u, fr2);
            fr3 = rdf32(sp + 4u);
            wrf32(sp + 0x24u, fr3);
            fr3 = rdf32(sp);
            wrf32(sp + 0x28u, fr3);
            wrf32(sp + 0x14u, fr5);
            wrf32(sp + 0x18u, fr4);
            /* push 0xe0000000 */
            wr32(sp - 4u, 0xe0000000u);
            call_583a6(sp - 4u, sp + 0x1cu, sp + 0x14u, r6, 0xff000000u);

            /* call 2, r15 = sp - 4 before; now sp - 8 after push */
            fr5 = rdf32(r13 + 8u);
            fr4 = rdf32(r13 + 4u);
            fr3 = 0.0f;
            r6 = rd32(r13 + 0x20u);
            wrf32(sp + 0x1cu, fr3);
            fr2 = rdf32(sp + 0xcu);
            wrf32(sp + 0x20u, fr2);
            fr3 = rdf32(sp + 4u);
            wrf32(sp + 0x24u, fr3);
            fr3 = rdf32(sp);
            wrf32(sp + 0x28u, fr3);
            wrf32(sp + 0x14u, fr5);
            wrf32(sp + 0x18u, fr4);
            wr32(sp - 8u, 0xe0000000u);
            call_583a6(sp - 8u, sp + 0x1cu, sp + 0x14u, r6, 0xff000000u);

            /* call 3 */
            fr5 = rdf32(r13 + 0xcu);
            fr3 = 0.0f;
            fr4 = rdf32(r13);
            r6 = rd32(r13 + 0x20u);
            wrf32(sp + 0x1cu, fr3);
            fr2 = rdf32(sp + 8u);
            wrf32(sp + 0x20u, fr2);
            fr3 = rdf32(sp + 0x10u);
            wrf32(sp + 0x24u, fr3);
            fr3 = rdf32(sp);
            wrf32(sp + 0x28u, fr3);
            wrf32(sp + 0x14u, fr4);
            wrf32(sp + 0x18u, fr5);
            wr32(sp - 12u, 0xe0000000u);
            call_583a6(sp - 12u, sp + 0x1cu, sp + 0x14u, r6, 0xff000000u);

            /* call 4 */
            fr5 = rdf32(r13 + 0xcu);
            fr4 = rdf32(r13 + 8u);
            fr3 = 0.0f;
            r6 = rd32(r13 + 0x20u);
            wrf32(sp + 0x1cu, fr3);
            fr2 = rdf32(sp + 0xcu);
            wrf32(sp + 0x20u, fr2);
            fr3 = rdf32(sp + 0x10u);
            wrf32(sp + 0x24u, fr3);
            fr3 = rdf32(sp);
            wrf32(sp + 0x28u, fr3);
            wrf32(sp + 0x14u, fr4);
            wrf32(sp + 0x18u, fr5);
            wr32(sp - 16u, 0xf0000000u);
            call_583a6(sp - 16u, sp + 0x1cu, sp + 0x14u, r6, 0xff000000u);
        } else {
            /* 8c074d80 */
            call_553fc(sp, 0x8c0fc51cu);

            fr3 = rdf32(r13 + 0x18u);
            fr2 = rdf32(r12 + 4u);
            fr2 = fr2 - fr3;
            fr3 = 1.0f;
            fr4 = fr2;
            fr4 = fr4 + fr3;
            fr2 = rdf32(r13 + 0x1cu);
            fr1 = rdf32(r12 + 8u);
            fr1 = fr1 - fr2;
            fr6 = fr4;
            fr5 = fr1;
            fr5 = fr5 + fr3;
            fr3 = rdf32(r13 + 0x10u);
            fr6 = fr6 + fr3;
            fr3 = rdf32(r13 + 0x14u);
            fr7 = fr5;
            fr7 = fr7 + fr3;
            call_512d0(sp, 0x7fffffffu, fr4, fr5, fr6, fr7);
        }
    }

    /* epilogue (8c074dbc): add #0x2c,r15; pops of PR, r10..r13 (entry values, unchanged) */
}
