#include "tc_rt.h"

/* Fill the stack arguments of a call made with r15 = sp: s[i] = word at @(4i,r15). */
static void set_stack_args(TcArgs *a, u32 sp)
{
    u32 i;
    for (i = 0; i < 8u; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c03054c(void)
{
    /* r15 at entry is not visible through tc_rt.h; the stack top is 0x8cffe000.
       The original pushes PR (r15-4), then adds -328 (0xfeb8), so the frame base
       is entry_r15 - 332. */
    u32 f = 0x8cffe000u - 332u;
    TcArgs a;
    f32 fl;
    s32 t6;
    s32 t7;

    /* jsr 0x8c0286e8, no arguments */
    a.r[0] = 0u; a.r[1] = 0u; a.r[2] = 0u; a.r[3] = 0u;
    a.fr[0] = 0.0f; a.fr[1] = 0.0f; a.fr[2] = 0.0f; a.fr[3] = 0.0f;
    a.fr[4] = 0.0f; a.fr[5] = 0.0f; a.fr[6] = 0.0f; a.fr[7] = 0.0f;
    set_stack_args(&a, f);
    (void)tc_call(0x8c0286e8u, &a);

    /* jsr 0x8c0624b6(f+280, 0, 0, 0) */
    a.r[0] = f + 280u; a.r[1] = 0u; a.r[2] = 0u; a.r[3] = 0u;
    set_stack_args(&a, f);
    (void)tc_call(0x8c0624b6u, &a);

    /* jsr 0x8c028528(f+316), fr4 = 0.0 */
    a.r[0] = f + 316u;
    a.fr[0] = 0.0f;
    set_stack_args(&a, f);
    (void)tc_call(0x8c028528u, &a);

    /* fr3 = literal 0x8c030614; store to f+324; then jsr 0x8c028528(f+268), fr4 = 1.0 */
    fl = rdf32(0x8c030614u);
    wrf32(f + 324u, fl);
    a.r[0] = f + 268u;
    a.fr[0] = 1.0f;
    set_stack_args(&a, f);
    (void)tc_call(0x8c028528u, &a);

    /* jsr 0x8c028660(f+12, f+280, 0x80000004, f+268), fr4/fr5 from literals, fr6 = fr7 = 1.0 */
    a.r[0] = f + 12u;
    a.r[1] = f + 280u;
    a.r[2] = 0x80000004u;
    a.r[3] = f + 268u;
    a.fr[1] = rdf32(0x8c030618u);
    a.fr[0] = rdf32(0x8c03061cu);
    a.fr[2] = 1.0f;
    a.fr[3] = 1.0f;
    set_stack_args(&a, f);
    (void)tc_call(0x8c028660u, &a);

    /* jsr 0x8c053f18(f+12) */
    a.r[0] = f + 12u;
    set_stack_args(&a, f);
    (void)tc_call(0x8c053f18u, &a);

    /* push 4000 on the stack (r15 = f-4), then jsr 0x8c0299a4(0, 0, ftrc(c430), ftrc(c434)) */
    wr32(f - 4u, 4000u);
    t7 = sh4_ftrc(rdf32(0x8c0fc434u));
    t6 = sh4_ftrc(rdf32(0x8c0fc430u));
    a.r[0] = 0u;
    a.r[1] = 0u;
    a.r[2] = (u32)t6;
    a.r[3] = (u32)t7;
    set_stack_args(&a, f - 4u);
    (void)tc_call(0x8c0299a4u, &a);

    /* jsr 0x8c028528(f), fr4 = 0.0 */
    a.r[0] = f;
    a.fr[0] = 0.0f;
    set_stack_args(&a, f - 4u);
    (void)tc_call(0x8c028528u, &a);

    /* jsr 0x8c061180(f, 0, 0x7fff, 0), fr4 = literal 0x8c030638 */
    a.r[0] = f;
    a.r[1] = 0u;
    a.r[2] = 0x7fffu;
    a.r[3] = 0u;
    a.fr[0] = rdf32(0x8c030638u);
    set_stack_args(&a, f - 4u);
    (void)tc_call(0x8c061180u, &a);

    /* jsr 0x8c028f6a(0x8c0d1718, rd32(0x8c0d17b0) + 8) */
    a.r[0] = 0x8c0d1718u;
    a.r[1] = rd32(0x8c0d17b0u) + 8u;
    set_stack_args(&a, f - 4u);
    (void)tc_call(0x8c028f6au, &a);
}
