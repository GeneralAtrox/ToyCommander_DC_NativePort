#include "tc_rt.h"

/* Callee stack-argument words: @(0,r15)..@(28,r15) of the caller frame at sp. */
static void load_stack_words(TcArgs *args, u32 sp)
{
    u32 i;
    for (i = 0; i < 8; i++) {
        args->s[i] = rd32(sp + 4u * i);
    }
}

/* jsr/bsr to a callee taking integer args in r4..r6 and returning r0. */
static u32 call_int(u32 target, u32 sp, u32 r4, u32 r5, u32 r6)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    load_stack_words(&args, sp);
    return tc_call(target, &args);
}

/* jsr/bsr to fn_8c05be7c: integer args r4..r6 and float arg fr4. */
static void call_int_flt(u32 target, u32 sp, u32 r4, u32 r5, u32 r6, f32 fr4)
{
    TcArgs args = {0};
    args.r[0] = r4;
    args.r[1] = r5;
    args.r[2] = r6;
    args.fr[0] = fr4;
    load_stack_words(&args, sp);
    (void)tc_call(target, &args);
}

s32 fn_8c05bfbc(u32 param_1, s32 param_2, u32 param_3)
{
    TcArgs args = {0};
    u32 p = (u32)param_2;
    u32 r9 = p + 4u;
    /* r15 after the prologue: entry sp 0x8cffe000 minus 24 (pushes) and 592 (frame) */
    u32 r15 = 0x8cffe000u - 616u;
    u32 r13 = r15 + 16u;
    u32 r12 = r15 + 400u;
    u32 r11 = r15 + 208u;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;

    wr32(r15, param_1);
    fr7 = rdf32(p + 0x14u);
    fr9 = rdf32(p + 0x20u);
    fr9 = fr9 - fr7;
    fr6 = rdf32(p + 0x18u);
    fr8 = rdf32(p + 0x24u);
    fr8 = fr8 - fr6;
    fr4 = rdf32(p + 0x1cu);
    fr5 = rdf32(p + 0x28u);
    fr5 = fr5 - fr4;
    wrf32(r15 + 12u, fr5);
    wrf32(r15 + 8u, fr8);
    wrf32(r15 + 4u, fr9);

    /* bsr 0x8c05bf46 (param_1, r15+16, r15+4) */
    (void)call_int(0x8c05bf46u, r15, param_1, r13, r15 + 4u);

    /* jsr 0x8c061498 (0x8c0fd58c) */
    args.r[0] = 0x8c0fd58cu;
    load_stack_words(&args, r15);
    (void)tc_callf(0x8c061498u, &args);

    /* jsr 0x8c061bec (param_1 + 0x24) */
    args.r[0] = param_1 + 0x24u;
    (void)tc_callf(0x8c061becu, &args);

    /* jsr 0x8c061bbc (r15+4, p+0x14) */
    (void)call_int(0x8c061bbcu, r15, r15 + 4u, r9 + 0x10u, 0u);

    fr4 = rdf32(r9 + 0x28u);
    /* bsr 0x8c05be7c (r15+400, r15+4, r15+16, fr4) */
    call_int_flt(0x8c05be7cu, r15, r12, r15 + 4u, r13, fr4);

    /* jsr 0x8c061bbc (r15+4, p+0x20) */
    (void)call_int(0x8c061bbcu, r15, r15 + 4u, r9 + 0x1cu, 0u);

    fr4 = rdf32(r9 + 0x2cu);
    /* bsr 0x8c05be7c (r15+208, r15+4, r15+16, fr4) */
    call_int_flt(0x8c05be7cu, r15, r11, r15 + 4u, r13, fr4);

    /* bsr 0x8c05bdd2 (r15+400, param_3) */
    (void)call_int(0x8c05bdd2u, r15, r12, param_3, 0u);
    /* bsr 0x8c05bdd2 (r15+208, param_3) */
    (void)call_int(0x8c05bdd2u, r15, r11, param_3, 0u);
    /* bsr 0x8c05be32 (r15+400, r15+208, param_3) */
    (void)call_int(0x8c05be32u, r15, r12, r11, param_3);

    return (s32)(p + 0x34u);
}
