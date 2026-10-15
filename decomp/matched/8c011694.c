#include "tc_rt.h"

/* s[0..7] = the words at @(0,r15)..@(28,r15) at the call. */
static void fill_stack_args(TcArgs *a, u32 sp)
{
    u32 i;

    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4 * i);
    }
}

void fn_8c011694(u32 param_2, u32 param_3, u32 param_4, u32 param_5)
{
    /* r15 is 0x8cffe000 at entry. The prologue pushes r13 and PR, then does add #-0x10,r15,
     * so the frame base is 0x8cffe000 - 0x18. The two pushed words are not reproduced: their
     * values are caller state this function cannot see. */
    u32 r15 = 0x8cffe000u - 0x18u;
    u32 r13;
    u32 r2;
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 r7;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 fr7;
    f32 fr8;
    f32 fr9;
    f32 fr10;
    TcArgs a;

    r13 = param_2;
    r5 = param_3;
    r4 = r5;
    r2 = r15;
    r3 = r15;
    sh4_fsca(param_4, &fr0, &fr1);
    r2 = r15 + 0xcu;
    r7 = r13 + 0x18u;
    r6 = r7 + 8u;
    wrf32(r2, fr0);
    r2 = r15;
    wrf32(r3, fr1);
    sh4_fsca(param_5, &fr0, &fr1);
    r3 = r15 + 8u;
    r2 = r15 + 4u;
    wrf32(r2, fr0);
    wrf32(r3, fr1);

    fr3 = rdf32(r15 + 4u);
    fr2 = rdf32(r15);
    fr5 = rdf32(r4);
    r4 += 4u;
    fr2 = fr2 * fr3;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr4 = rdf32(r4);
    fr7 = fr2;
    fr7 = -fr7;
    fr6 = fr6 * fr7;
    fr5 = fr5 * fr7;
    fr4 = fr4 * fr7;
    wrf32(r6, fr4);
    r6 -= 4u;
    wrf32(r6, fr6);
    r6 = r5;
    wrf32(r7, fr5);
    r7 = r13 + 0x18u;
    fr3 = rdf32(r15 + 8u);
    r4 = r7;
    fr10 = rdf32(r15);
    r6 += 0xcu;
    fr5 = rdf32(r4);
    r4 += 4u;
    fr8 = rdf32(r6);
    r6 += 4u;
    fr10 = fr10 * fr3;
    fr7 = rdf32(r4);
    r4 += 4u;
    fr9 = rdf32(r6);
    r6 += 4u;
    fr6 = rdf32(r4);
    fr4 = rdf32(r6);
    r6 = r5;
    fr0 = fr10;
    fr5 = fr0 * fr8 + fr5;
    fr6 = fr0 * fr4 + fr6;
    r6 += 0x18u;
    fr7 = fr0 * fr9 + fr7;
    wrf32(r4, fr6);
    r4 -= 4u;
    wrf32(r4, fr7);
    wrf32(r7, fr5);
    r7 = r13;
    fr10 = rdf32(r15 + 12u);
    fr10 = -fr10;
    r7 += 0x18u;
    fr8 = rdf32(r6);
    r6 += 4u;
    r4 = r7;
    fr6 = rdf32(r4);
    r4 += 4u;
    fr9 = rdf32(r6);
    r6 += 4u;
    fr5 = rdf32(r4);
    r4 += 4u;
    fr4 = rdf32(r6);
    r6 = r13;
    fr7 = rdf32(r4);
    r6 += 0x18u;
    fr0 = fr10;
    fr5 = fr0 * fr9 + fr5;
    fr7 = fr0 * fr4 + fr7;
    fr6 = fr0 * fr8 + fr6;
    wrf32(r4, fr7);
    r4 -= 4u;
    wrf32(r4, fr5);
    r4 = r13 + 0xcu;
    wrf32(r7, fr6);

    r2 = rd32(r5 + 0x18u);
    r7 = r13;
    r3 = rd32(r5 + 0x1cu);
    wr32(r13 + 0xcu, r2);
    wr32(r13 + 0x10u, r3);
    r2 = rd32(r5 + 0x20u);
    r5 = r13 + 8u;
    wr32(r13 + 0x14u, r2);

    fr10 = rdf32(r4);
    r4 += 4u;
    fr7 = rdf32(r6);
    r6 += 4u;
    fr9 = rdf32(r4);
    r4 += 4u;
    fr5 = rdf32(r4);
    fr6 = rdf32(r6);
    r6 += 4u;
    fr3 = fr9;
    fr9 = fr9 * fr7;
    fr4 = rdf32(r6);
    fr2 = fr5;
    fr5 = fr5 * fr7;
    fr3 = fr3 * fr4;
    r2 = 0x8c0612f4u;
    fr2 = fr2 * fr6;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr6;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    r5 = r7;
    wrf32(r7, fr8);
    r4 = r7;

    /* call 0x8c0612f4(r4 = r7, r5) */
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = fr10;
    a.fr[7] = 0.0f;
    fill_stack_args(&a, r15);
    tc_call(r2, &a);

    r4 = r13;
    r6 = r13;
    fr6 = rdf32(r6);
    r6 += 4u;
    r4 += 0x18u;
    fr10 = rdf32(r4);
    r4 += 4u;
    r7 = r13;
    fr7 = rdf32(r6);
    r6 += 4u;
    r7 += 0xcu;
    fr9 = rdf32(r4);
    r4 += 4u;
    r5 = r7;
    fr4 = rdf32(r6);
    r5 += 8u;
    fr3 = fr9;
    fr9 = fr9 * fr6;
    fr3 = fr3 * fr4;
    fr5 = rdf32(r4);
    fr2 = fr5;
    fr5 = fr5 * fr6;
    fr2 = fr2 * fr7;
    fr8 = fr3;
    fr3 = fr10;
    fr10 = fr10 * fr7;
    fr3 = fr3 * fr4;
    fr8 = fr8 - fr2;
    fr4 = fr10;
    fr4 = fr4 - fr9;
    fr5 = fr5 - fr3;
    wrf32(r5, fr4);
    r5 -= 4u;
    wrf32(r5, fr5);
    r5 = r13 + 0xcu;
    wrf32(r7, fr8);
    r2 = 0x8c0612f4u;
    r4 = r13 + 0xcu;

    /* call 0x8c0612f4(r4 = r13 + 12, r5 = r13 + 12) */
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = fr10;
    a.fr[7] = 0.0f;
    fill_stack_args(&a, r15);
    tc_call(r2, &a);

    r3 = 0x8c062e1eu;
    r5 = r13;
    r4 = r13;

    /* call 0x8c062e1e(r4 = r13, r5 = r13) */
    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    a.fr[5] = fr9;
    a.fr[6] = fr10;
    a.fr[7] = 0.0f;
    fill_stack_args(&a, r15);
    tc_call(r3, &a);
}
