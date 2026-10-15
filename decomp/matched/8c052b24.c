#include "tc_rt.h"

/* Fills the argument block of one call: r4..r7, fr4 and fr5, zero for the other
 * float registers, and the words at @(0,r15).. with r15 = sp at the call. */
static void set_args(TcArgs *a, u32 sp, u32 r4, u32 r5, u32 r6, u32 r7, f32 fr4, f32 fr5)
{
    u32 i;

    a->r[0] = r4;
    a->r[1] = r5;
    a->r[2] = r6;
    a->r[3] = r7;
    a->fr[0] = fr4;
    a->fr[1] = fr5;
    for (i = 2; i < 8; i++) {
        a->fr[i] = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        a->s[i] = rd32(sp + 4u * i);
    }
}

void fn_8c052b24(u32 param_r4, f32 param_fr4, f32 param_fr5, f32 param_fr6)
{
    TcArgs a;
    u32 sp;
    u32 r4;
    u32 r13;
    u32 p;
    f32 c1;
    f32 c2;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;

    /* r15 after the prologue: entry 0x8cffe000, minus 6 saved words (0x18) and the 0x1c frame */
    sp = 0x8cffdfccu;
    r13 = param_r4;

    wrf32(sp + 0x10u, param_fr4);
    wrf32(sp + 0x0cu, param_fr5);
    if (rdf32(sp + 0x10u) > rdf32(0x8c110e04u)) {
        goto L_end;
    }
    if (rdf32(sp + 0x0cu) > rdf32(0x8c110e08u)) {
        goto L_end;
    }
    p = rd32(0x8c0fc384u);
    r4 = p;
    if ((s32)rd32(p) <= 0 && rd32(p + 8u) == 0xffffffffu) {
        goto L_end;
    }
    if (r13 == 0u) {
        goto L_end;
    }
    if (rd8(r13) == 0u) {
        goto L_end;
    }

    wrf32(sp + 0x18u, rdf32(0x8c0a77a4u));
    wr32(0x8c0fc388u, 1u);
    wrf32(0x8c0a77a4u, param_fr6);
    c1 = rdf32(0x8c052d8cu);
    f2 = rdf32(sp + 0x10u);
    if (!(f2 == c1)) {
        goto L_bb4;
    }

    c2 = rdf32(0x8c052d90u);
    f0 = rdf32(0x8c0fc430u);
    f0 = f0 * c2;
    wrf32(sp - 4u, f0);
    r4 = r13;
    set_args(&a, sp - 4u, r4, 0u, 0u, 0u, 0.0f, 0.0f);
    f0 = tc_callf(0x8c052e5au, &a);
    f2 = rdf32(sp - 4u);
    f3 = rdf32(0x8c052d90u);
    f0 = f0 * f3;
    f2 = f2 - f0;
    wrf32(sp + 0x10u, f2);

L_bb4:
    c1 = rdf32(0x8c052d8cu);
    f2 = rdf32(sp + 0x0cu);
    if (!(f2 == c1)) {
        goto L_bd8;
    }
    p = rd32(0x8c0fc384u);
    c2 = rdf32(0x8c052d90u);
    f3 = rdf32(p + 0x14u);
    f0 = rdf32(0x8c0fc434u);
    f3 = f3 * c2;
    f0 = f0 * c2;
    f0 = f0 - f3;
    wrf32(sp + 0x0cu, f0);

L_bd8:
    c2 = rdf32(0x8c052d90u);
    f4 = rdf32(sp + 0x10u);
    f4 = f4 + c2;
    set_args(&a, sp, r4, 0u, 0u, 0u, f4, 0.0f);
    f0 = tc_callf(0x8c068140u, &a);
    wrf32(sp, f0);
    c2 = rdf32(0x8c052d90u);
    f4 = rdf32(sp + 0x0cu);
    f4 = f4 + c2;
    set_args(&a, sp, r4, 0u, 0u, 0u, f4, 0.0f);
    f0 = tc_callf(0x8c068140u, &a);
    wrf32(sp + 0x14u, f0);

    if (rd8(r13) == 0u) {
        goto L_c58;
    }

L_loop:
    set_args(&a, sp, r13, sp + 4u, 0u, 0u, 0.0f, 0.0f);
    r13 = tc_call(0x8c052ac2u, &a);
    if ((s32)rd32(sp + 4u) <= 0x20) {
        goto L_c3c;
    }
    set_args(&a, sp, 0u, rd32(sp + 4u), sp + 8u, 0u, 0.0f, 0.0f);
    (void)tc_call(0x8c0525eeu, &a);
    f2 = rdf32(sp);
    f3 = rdf32(sp + 8u);
    f1 = rdf32(0x8c110e04u);
    f2 = f2 + f3;
    if (f2 > f1) {
        goto L_c58;
    }
    f4 = rdf32(sp);
    f5 = rdf32(sp + 0x14u);
    set_args(&a, sp, rd32(sp + 4u), 0u, 0u, 0u, f4, f5);
    (void)tc_call(0x8c052630u, &a);
    f3 = rdf32(sp + 8u);
    goto L_c42;

L_c3c:
    p = rd32(0x8c0fc384u);
    f3 = rdf32(p + 0x24u);

L_c42:
    f2 = rdf32(sp);
    f2 = f2 + f3;
    wrf32(sp, f2);
    p = rd32(0x8c0fc384u);
    f3 = rdf32(p + 0x20u);
    f2 = f2 + f3;
    wrf32(sp, f2);
    if (rd8(r13) != 0u) {
        goto L_loop;
    }

L_c58:
    f3 = rdf32(sp + 0x18u);
    wrf32(0x8c0a77a4u, f3);
    wr32(0x8c0a76f4u, 0u);
    wr32(0x8c0fc388u, 0u);

L_end:
    return;
}
