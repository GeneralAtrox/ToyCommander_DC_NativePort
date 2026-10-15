#include "tc_rt.h"

/* Fills the callee's stack-argument words from @(0,r15)..@(28,r15) at the call. */
static void set_stack_args(TcArgs *args, u32 sp)
{
    u32 k;

    for (k = 0; k < 8; k++) {
        args->s[k] = rd32(sp + 4 * k);
    }
}

void fn_8c0486e0(u32 param_2)
{
    /* r15 after the prologue: 0x8cffe000 - 0x28 (seven pushes, then add #-0xc). */
    const u32 sp = 0x8cffdfd8u;
    const u32 tbl = 0x8c0d8414u;    /* r11 */
    const u32 g_ptr = 0x8c0a5a64u;  /* r10 */
    u32 rec = 0x8c0d64d4u;          /* r8, r12, r13: current 20-byte record */
    s32 i = 0;                      /* r9 */
    s32 count;
    u32 r5;
    u32 r3;
    u32 g;
    u32 base;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    TcArgs args = {0};

    /* 8c0486f0..8c048708 */
    fr3 = rdf32(0x8c048778u);
    fr2 = rdf32(0x8c0a7310u);
    fr2 = fr2 * fr3;
    wrf32(sp + 4u, fr2);
    fr1 = rdf32(param_2);
    wrf32(sp, fr1);
    fr0 = rdf32(sp);
    fr1 = 0.0f;
    if (fr1 > fr0) {
        wrf32(sp, fr1);
    }

    /* 8c04870c..8c048730 */
    fr3 = rdf32(tbl + 4u);
    fr5 = rdf32(tbl + 0xcu);
    fr4 = rdf32(0x8c0a7314u);
    fr5 = fr5 - fr3;
    if (fr4 > fr5) {
        fr4 = fr4 - fr5;
        fr3 = rdf32(sp);
        if (fr3 > fr4) {
            wrf32(sp, fr4);
        }
    } else {
        fr3 = 0.0f;
        wrf32(sp, fr3);
    }
    fr3 = rdf32(sp);
    wrf32(param_2, fr3);
    fr2 = rdf32(tbl + 4u);
    fr3 = rdf32(sp);
    fr2 = fr2 - fr3;
    wrf32(sp, fr2);

    /* 8c048748..8c04874c: first call, 8c052568(fr4 = global, fr5 = 0, fr6 = 0, r4 = *g_ptr) */
    fr4 = rdf32(0x8c0a7310u);
    fr5 = 0.0f;
    fr6 = 0.0f;
    args.r[0] = rd32(g_ptr);
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = fr6;
    set_stack_args(&args, sp);
    tc_call(0x8c052568u, &args);

    /* 8c048750..8c048758 */
    rec = 0x8c0d64d4u;

    /* 8c04889e: loop head, runs while i < *(s32 *)0x8c0a7308 */
    for (;;) {
        count = (s32)rd32(0x8c0a7308u);
        if (i >= count) {
            return;
        }

        /* 8c0487ac..8c0487dc: first range test; the function returns when it fails. */
        fr3 = rdf32(sp);
        fr4 = rdf32(tbl + 0xcu);
        fr2 = rdf32(rec + 4u);
        fr2 = fr2 + fr3;
        if (!(fr4 > fr2)) {
            return;
        }
        fr5 = rdf32(tbl + 4u);
        fr2 = rdf32(rec + 4u);
        fr3 = rdf32(sp);
        fr2 = fr2 + fr3;
        fr1 = rdf32(sp + 4u);
        fr2 = fr2 + fr1;

        /* 8c0487de..8c048896: when the second test fails, skip to the next record. */
        if (fr2 > fr5) {
            /* 8c0487f2..8c04880c */
            r5 = 255u;
            if (fr2 > fr4) {
                fr3 = rdf32(rec + 4u);
                fr4 = fr4 - fr3;
                fr3 = rdf32(sp);
                fr4 = fr4 - fr3;
                fr1 = fr4;
                fr2 = rdf32(0x8c0488c8u);
                fr1 = fr1 * fr2;
                fr0 = rdf32(sp + 4u);
                fr1 = fr1 / fr0;
                r5 = (u32)sh4_ftrc(fr1);
            }

            /* 8c04880e..8c048834 */
            fr3 = rdf32(sp);
            fr2 = rdf32(rec + 4u);
            fr2 = fr2 + fr3;
            if (fr5 > fr2) {
                fr3 = rdf32(sp);
                fr2 = rdf32(rec + 4u);
                fr1 = rdf32(sp + 4u);
                fr2 = fr2 + fr3;
                fr0 = rdf32(0x8c0488c8u);
                fr2 = fr2 + fr1;
                fr2 = fr2 - fr5;
                fr2 = fr2 * fr0;
                fr2 = fr2 / fr1;
                r5 = (u32)sh4_ftrc(fr2);
            }

            /* 8c048836..8c048840: a zero result becomes 1; the value is stored shifted to the top byte. */
            if (r5 == 0u) {
                r5 = 1u;
            }
            r5 = r5 << 24;
            wr32(sp + 8u, r5);
            g = rd32(g_ptr);
            r3 = rd32(rec + 0x10u);
            r5 = r5 + r3;
            base = (g != 0u) ? g : 0x8c0fc35cu;
            wr32(base + 0xcu, r5);

            /* 8c04884e..8c048862: first call, 8c052b24(r4 = rec[8], fr4 = rec[0], fr5, fr6) */
            fr6 = rdf32(0x8c0488d0u);
            fr5 = rdf32(rec + 4u);
            fr3 = rdf32(sp);
            fr5 = fr5 + fr3;
            args.r[0] = rd32(rec + 8u);
            fr4 = rdf32(rec);
            args.fr[0] = fr4;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            set_stack_args(&args, sp);
            tc_call(0x8c052b24u, &args);

            /* 8c048864..8c048874 */
            g = rd32(g_ptr);
            r5 = rd32(sp + 8u);
            r5 = r5 + 0xff11429eu;
            base = (g != 0u) ? g : 0x8c0fc35cu;
            wr32(base + 0xcu, r5);

            /* 8c048878..8c048894: second call, 8c052b24 */
            fr6 = rdf32(0x8c0488dcu);
            fr3 = rdf32(sp);
            fr2 = rdf32(rec + 4u);
            fr1 = rdf32(0x8c0488e0u);
            fr2 = fr2 + fr3;
            fr4 = rdf32(rec);
            fr3 = rdf32(0x8c0488e4u);
            fr5 = fr2;
            fr5 = fr5 + fr1;
            fr4 = fr4 + fr3;
            args.r[0] = rd32(rec + 8u);
            args.fr[0] = fr4;
            args.fr[1] = fr5;
            args.fr[2] = fr6;
            set_stack_args(&args, sp);
            tc_call(0x8c052b24u, &args);
        }

        /* 8c048896..8c04889c */
        i = i + 1;
        rec = rec + 20u;
    }
}
