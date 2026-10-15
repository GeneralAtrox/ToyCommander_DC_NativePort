#include "tc_rt.h"

/* Copies the nine words at src to dst, in the order the original reads and writes them:
   each pair is read, then the pair is written. */
static void copy36(u32 dst, u32 src)
{
    u32 a;
    u32 b;

    a = rd32(src);
    b = rd32(src + 4);
    wr32(dst, a);
    wr32(dst + 4, b);
    a = rd32(src + 8);
    b = rd32(src + 12);
    wr32(dst + 8, a);
    wr32(dst + 12, b);
    a = rd32(src + 16);
    b = rd32(src + 20);
    wr32(dst + 16, a);
    wr32(dst + 20, b);
    a = rd32(src + 24);
    b = rd32(src + 28);
    wr32(dst + 24, a);
    wr32(dst + 28, b);
    a = rd32(src + 32);
    wr32(dst + 32, a);
}

/* Sets r4..r7 and the stack words s0..s7 (the words at @(0..28,r15) at the call).
   The float arguments are cleared here; the caller sets the ones it passes. */
static void set_args(TcArgs *args, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    u32 i;

    args->r[0] = r4;
    args->r[1] = r5;
    args->r[2] = r6;
    args->r[3] = r7;
    for (i = 0; i < 8; i++) {
        args->fr[i] = 0.0f;
        args->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c02da80(void)
{
    TcArgs args;
    u32 sp;
    u32 r0;
    u32 r1;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r9;
    u32 r12;
    u32 r13;
    u32 fpul;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;

    /* r15 is 0x8cffe000 at entry. The prologue pushes 7 words (28 bytes) and allocates a 400-byte frame. */
    sp = 0x8cffe000u - 28u - 400u;
    r13 = 0;
    r12 = 0;
    r3 = rd32(0x8c0a5ae0u);
    if (r3 == 0) {
        goto L_ret;
    }
    r3 = rd32(0x8c0a5ae4u);
    if (r3 == 0) {
        goto L_ret;
    }

    set_args(&args, sp, 0, 0, 0, 0);
    tc_call(0x8c0286e8u, &args);

    set_args(&args, sp, sp + 352u, 0, 0, 0);
    tc_call(0x8c0624b6u, &args);

    set_args(&args, sp, sp + 388u, 0, 0, 0);
    args.fr[0] = 0.0f;
    tc_call(0x8c028528u, &args);

    fr3 = rdf32(0x8c02db98u);
    wrf32(sp + 396u, fr3);
    set_args(&args, sp, sp + 340u, 0, 0, 0);
    args.fr[0] = 1.0f;
    tc_call(0x8c028528u, &args);

    fr5 = rdf32(0x8c02db9cu);
    fr4 = rdf32(0x8c02dba0u);
    set_args(&args, sp, sp + 84u, sp + 352u, 0x80000004u, sp + 340u);
    args.fr[0] = fr4;
    args.fr[1] = fr5;
    args.fr[2] = 1.0f;
    args.fr[3] = 1.0f;
    tc_call(0x8c028660u, &args);

    set_args(&args, sp, sp + 84u, 0, 0, 0);
    tc_call(0x8c053f18u, &args);

    /* mov.l r3,@-r15 (r3 = 4000): the stack argument for the call below, popped after it */
    sp = sp - 4u;
    wr32(sp, 4000u);
    fr3 = rdf32(0x8c0fc434u);
    fpul = (u32)sh4_ftrc(fr3);
    fr3 = rdf32(0x8c0fc430u);
    r7 = fpul;
    fpul = (u32)sh4_ftrc(fr3);
    r6 = fpul;
    set_args(&args, sp, 0, 0, r6, r7);
    tc_call(0x8c0299a4u, &args);
    sp = sp + 4u;

    set_args(&args, sp, sp + 72u, 0, 0, 0);
    args.fr[0] = 0.0f;
    tc_call(0x8c028528u, &args);

    fr4 = rdf32(0x8c02db98u);
    set_args(&args, sp, sp + 72u, 0, 32767u, 0);
    args.fr[0] = fr4;
    tc_call(0x8c061180u, &args);

    r0 = rd32(0x8c0ce62cu);
    r4 = rd32(0x8c0a5ae0u);
    if (r0 == 1 || r0 == 3 || r0 == 4 || r0 == 5 || r0 == 6 || r0 == 9) {
        r13 = rd32(0x8c0a5ae4u);
    } else if (r0 == 2) {
        r13 = r4;
    } else if (r0 == 7 || r0 == 8) {
        r13 = r4;
        r12 = rd32(0x8c0a5ae8u);
    }
    if (r13 == 0) {
        goto L_ret;
    }

    r9 = sp + 36u;
    copy36(r9, r13);
    if (r12 != 0) {
        copy36(sp, r12);
    }

    r0 = rd32(0x8c0ce62cu);
    if (r0 != 8) {
        r5 = rd32(0x8c0a76c4u);
        set_args(&args, sp, r13, r5, 0, 0);
        r0 = tc_call(0x8c05078cu, &args);
        wr32(0x8c0d35d8u, r0);
    }

    r0 = rd32(0x8c0ce62cu);
    if (r0 == 7 && r12 != 0) {
        set_args(&args, sp, r12, rd32(0x8c0a76c4u), 0, 0);
        tc_call(0x8c05078cu, &args);
    }

    r4 = 1;
    r2 = rd32(0x8c0d35d8u);
    if ((r2 & r4) == 0) {
        goto L_df96;
    }

    r0 = rd32(0x8c0ce62cu);
    r3 = 9;
    if (r0 != 8) {
        r1 = rd32(0x8c0ce62cu) + 1u;
        wr32(0x8c0ce62cu, r1);
    }
    r2 = rd32(0x8c0ce62cu);
    if ((s32)r2 > (s32)r3) {
        wr32(0x8c0ce62cu, r4);
    }

    r4 = rd32(0x8c0a5ae4u);
    r0 = rd32(0x8c0ce62cu);
    r5 = rd32(0x8c0a5ae0u);
    switch (r0) {
    case 1:
        r13 = r4;
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r7 = rd32(0x8c0a76c4u);
        r6 = rd32(0x8c0ce60cu);
        goto L_df62;
    case 2:
        r13 = r5;
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r6 = rd32(0x8c0ce624u);
        r7 = rd32(0x8c0a76c4u);
        set_args(&args, sp, r13, 0x8c0cdcd4u, r6, r7);
        tc_call(0x8c0286f8u, &args);
        goto L_df6a;
    case 3:
        r13 = r4;
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r7 = rd32(0x8c0a76c4u);
        r6 = rd32(0x8c0ce610u);
        goto L_df62;
    case 4:
        r13 = r4;
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r7 = rd32(0x8c0a76c4u);
        r6 = rd32(0x8c0ce614u);
        goto L_df62;
    case 5:
        r13 = r4;
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r7 = rd32(0x8c0a76c4u);
        r6 = rd32(0x8c0ce618u);
        goto L_df62;
    case 6:
        r13 = r4;
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r7 = rd32(0x8c0a76c4u);
        r6 = rd32(0x8c0ce61cu);
        goto L_df62;
    case 7:
        r13 = r5;
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r6 = rd32(0x8c0ce628u);
        r7 = rd32(0x8c0a76c4u);
        set_args(&args, sp, r13, 0x8c0cdcd4u, r6, r7);
        tc_call(0x8c0286f8u, &args);
        r12 = rd32(0x8c0a5ae8u);
        if (r12 != 0) {
            copy36(sp, r12);
        }
        r6 = rd32(0x8c0ce630u);
        r7 = rd32(0x8c0a76c4u);
        set_args(&args, sp, r12, 0x8c0ce634u, r6, r7);
        tc_call(0x8c0286f8u, &args);
        wr32(0x8c0a6114u, 0);
        goto L_df6a;
    case 8:
        r13 = r5;
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r12 = rd32(0x8c0a5ae8u);
        if (r12 != 0) {
            copy36(sp, r12);
        }
        r3 = rd32(0x8c0a6114u);
        if (r3 == 0) {
            r1 = rd32(0x8c0a76c4u) + 3000u;
            wr32(0x8c0a6114u, r1);
            set_args(&args, sp, 0x8c0d3598u, 52u, 0, 0);
            tc_call(0x8c04eed8u, &args);
            wr32(0x8c0d3598u, 27u);
        }
        goto L_df6a;
    case 9:
        wr32(0x8c0a6114u, 0);
        r13 = rd32(0x8c0a5ae4u);
        if (r13 != 0) {
            copy36(r9, r13);
        }
        r6 = rd32(0x8c0ce620u);
        r7 = rd32(0x8c0a76c4u);
        goto L_df62;
    default:
        goto L_df6a;
    }

L_df62:
    set_args(&args, sp, r13, 0x8c0cdcd4u, r6, r7);
    tc_call(0x8c0286f8u, &args);

L_df6a:
    fr5 = rdf32(0x8c02e01cu);
    fr4 = rdf32(0x8c02e020u);
    if (r13 != 0) {
        wrf32(r13 + 36u, fr4);
        wrf32(r13 + 40u, fr5);
        wrf32(r13 + 44u, 0.0f);
    }
    if (r12 != 0) {
        wrf32(r12 + 36u, fr4);
        wrf32(r12 + 40u, fr5);
        wrf32(r12 + 44u, 0.0f);
    }

L_df96:
    if (r13 == 0) {
        goto L_ret;
    }
    r0 = rd32(0x8c0ce62cu);
    if (r0 != 8) {
        set_args(&args, sp, r13, rd32(0x8c0cdd18u) + 8u, 0, 0);
        tc_call(0x8c028f6au, &args);
    }

    r0 = rd32(0x8c0ce62cu);
    if (r0 == 7 && r12 != 0) {
        set_args(&args, sp, r12, rd32(0x8c0ce678u) + 8u, 0, 0);
        tc_call(0x8c028f6au, &args);
        goto L_e070;
    }
    if (r0 != 8 || r12 == 0) {
        goto L_e070;
    }

    wr32(0x8c0fc3a8u, 0x8c0d3598u);
    r2 = rd32(0x8c0a6114u);
    r1 = rd32(0x8c0a76c4u);
    r4 = 0x8c0fc3acu;
    if (r1 >= r2) {
        goto L_e044;
    }
    r3 = rd32(0x8c0a76c4u);
    r2 = r2 - r3;
    fpul = r2;
    fr3 = (f32)(s32)fpul;
    if ((s32)r2 < 0) {
        fpul = 0x4f800000u;
        fr2 = 4294967296.0f;
        fr3 = fr3 + fr2;
    }
    fr2 = rdf32(0x8c02e040u);
    fr3 = fr3 * fr2;
    fr2 = 1.0f;
    fr2 = fr2 - fr3;
    wrf32(r4, fr2);
    goto L_e05e;

L_e044:
    fr3 = 1.0f;
    wrf32(r4, fr3);
    r3 = rd32(0x8c0ce62cu) + 1u;
    wr32(0x8c0ce62cu, r3);
    r6 = rd32(0x8c0ce620u);
    r7 = rd32(0x8c0a76c4u);
    r13 = rd32(0x8c0a5ae4u);
    set_args(&args, sp, r13, 0x8c0cdcd4u, r6, r7);
    tc_call(0x8c0286f8u, &args);

L_e05e:
    set_args(&args, sp, r12, rd32(0x8c0ce678u) + 8u, 0, 0);
    tc_call(0x8c028f6au, &args);
    wr32(0x8c0fc3a8u, 0);

L_e070:
    if (r13 != 0) {
        copy36(r13, r9);
    }
    if (r12 != 0) {
        copy36(r12, sp);
    }

L_ret:
    return;
}
