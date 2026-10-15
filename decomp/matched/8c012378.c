#include "tc_rt.h"

/* Callee argument block: r4..r7, the stack words @(0..28,r15) of the frame at sp, and no float args. */
static TcArgs make_args(u32 sp, u32 r4, u32 r5, u32 r6, u32 r7)
{
    TcArgs a = {0};
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8; i++) {
        a.s[i] = rd32(sp + 4 * i);
    }
    return a;
}

void fn_8c012378(s32 param_2, u32 param_s2, u32 param_s5)
{
    TcArgs ca;
    u32 sp = 0x8cffe000u - 0x9cu;
    u32 g = 0x8c0d5904u + (u32)param_2 * 620u;
    u32 pb;
    u32 pa;
    u32 pc;
    u32 pb2;
    u32 off;
    u32 r2;
    u32 r3;
    u32 i;
    s32 fpul;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;

    /* Stack arguments are read from guest memory where the original reads them (sp+0xa4, sp+0xb0). */
    (void)param_s2;
    (void)param_s5;

    wr32(sp + 0x8u, (u32)param_2);
    pb = rd32(g + 0x84u);
    pa = rd32(pb + 0x108u);
    pc = rd32(pb + 0x10cu);

    /* 8c0115fe(r4 = sp+0x74; fr4, fr5, fr6 from pa) */
    ca = make_args(sp, sp + 0x74u, 0u, 0u, 0u);
    ca.fr[0] = rdf32(pa + 0x8u);
    ca.fr[1] = rdf32(pa + 0x14u);
    ca.fr[2] = rdf32(pa + 0x20u);
    (void)tc_call(0x8c0115fe, &ca);

    /* 8c0612cc(r4 = pa+0xa8, r5 = sp+0x74) */
    ca = make_args(sp, pa + 0xa8u, sp + 0x74u, 0u, 0u);
    f0 = tc_callf(0x8c0612cc, &ca);

    /* 8c01160c(r4 = sp+0x68, r5 = sp+0x74, fr4 = f0) */
    ca = make_args(sp, sp + 0x68u, sp + 0x74u, 0u, 0u);
    ca.fr[0] = f0;
    (void)tc_call(0x8c01160c, &ca);

    /* 8c011686(r4 = sp+0xc0, r5 = pa+0x24); result to sp+0x10 */
    ca = make_args(sp, sp + 0xc0u, pa + 0x24u, 0u, 0u);
    f0 = tc_callf(0x8c011686, &ca);
    wrf32(sp + 0x10u, f0);

    /* 8c061394(r4 = pa+0xa8; fr4, fr5, fr6 from pa) */
    ca = make_args(sp, pa + 0xa8u, 0u, 0u, 0u);
    ca.fr[0] = rdf32(pa + 0x8u);
    ca.fr[1] = rdf32(pa + 0x14u);
    ca.fr[2] = rdf32(pa + 0x20u);
    f0 = tc_callf(0x8c061394, &ca);

    /* f0 < 0 selects the 0x2f0 slot of the table at pc, otherwise 0x2f4 */
    f3 = 0.0f;
    off = (f3 > f0) ? 0x2f0u : 0x2f4u;
    f2 = rdf32(pc + off);
    wrf32(sp + 0xcu, f2);

    /* 8c011646(r4 = sp+0x74, r5 = sp+0xc0, r6 = pa+0x24) */
    ca = make_args(sp, sp + 0x74u, sp + 0xc0u, pa + 0x24u, 0u);
    (void)tc_call(0x8c011646, &ca);

    /* 8c0612f4(r4 = sp+0x74, r5 = sp+0x74) */
    ca = make_args(sp, sp + 0x74u, sp + 0x74u, 0u, 0u);
    (void)tc_call(0x8c0612f4, &ca);

    /* 8c0612cc(r4 = sp+0x74, r5 = sp+0x68) */
    ca = make_args(sp, sp + 0x74u, sp + 0x68u, 0u, 0u);
    f0 = tc_callf(0x8c0612cc, &ca);

    f3 = rdf32(sp + 0xcu);
    f0 = f0 / f3;
    wrf32(sp + 0xcu, f0);
    f3 = rdf32(0x8c012518u);
    f4 = rdf32(sp + 0x10u);
    f0 = f0 * f3;
    f4 = f4 - f0;

    /* 8c01160c(r4 = sp+0x74, r5 = sp+0x74, fr4 = f4) */
    ca = make_args(sp, sp + 0x74u, sp + 0x74u, 0u, 0u);
    ca.fr[0] = f4;
    (void)tc_call(0x8c01160c, &ca);

    /* 8c062d5a(r4 = sp+0x74, r5 = sp+0x9c, r6 = sp+0x74) */
    ca = make_args(sp, sp + 0x74u, sp + 0x9cu, sp + 0x74u, 0u);
    (void)tc_call(0x8c062d5a, &ca);

    pb2 = rd32(pb + 0x108u);

    /* 8c0115fe(r4 = sp+0x14; fr4, fr5, fr6 from pa) */
    ca = make_args(sp, sp + 0x14u, 0u, 0u, 0u);
    ca.fr[0] = rdf32(pa + 0x4u);
    ca.fr[1] = rdf32(pa + 0x10u);
    ca.fr[2] = rdf32(pa + 0x1cu);
    (void)tc_call(0x8c0115fe, &ca);

    /* 8c062310(r4 = sp+0x44, r5 = sp+0x14) */
    ca = make_args(sp, sp + 0x44u, sp + 0x14u, 0u, 0u);
    (void)tc_call(0x8c062310, &ca);

    /* 8c0115fe(r4 = sp+0x14; fr4, fr5, fr6 from the stack arguments) */
    ca = make_args(sp, sp + 0x14u, 0u, 0u, 0u);
    ca.fr[0] = rdf32(sp + 0xa4u);
    ca.fr[1] = rdf32(sp + 0xb0u);
    ca.fr[2] = rdf32(sp + 0xbcu);
    (void)tc_call(0x8c0115fe, &ca);

    /* 8c012664(r4 = sp+4, r5 = sp, r6 = sp+0x14, r7 = sp+0x44) */
    ca = make_args(sp, sp + 4u, sp, sp + 0x14u, sp + 0x44u);
    (void)tc_call(0x8c012664, &ca);

    /* 8c061394(r4 = pa+0xcc; fr4, fr5, fr6 from pa) */
    ca = make_args(sp, pa + 0xccu, 0u, 0u, 0u);
    ca.fr[0] = rdf32(pa + 0x4u);
    ca.fr[1] = rdf32(pa + 0x10u);
    ca.fr[2] = rdf32(pa + 0x1cu);
    f0 = tc_callf(0x8c061394, &ca);

    f2 = rdf32(pb2 + 0x138u);
    f3 = 0.0f;
    f4 = f0;
    f5 = f0;
    f5 = -f5;
    if (f2 == f3) {
        f2 = rdf32(0x8c01252cu);
    } else {
        f2 = rdf32(0x8c012528u);
    }
    f4 = f5;
    f1 = rdf32(pb2 + 0x120u);
    f1 = f1 * f2;
    f4 = f4 / f1;
    /* The original compares f4 against 1.0 here, but both outcomes reach the same multiply below. */
    f3 = 1.0f;
    f5 = rdf32(0x8c012530u);
    f4 = f4 * f5;

    f2 = f4;
    r3 = rd32(g + 0x1bcu);
    f0 = rdf32(0x8c012648u);
    fpul = (s32)r3;
    f3 = (f32)fpul;
    f3 = f3 - f4;
    f2 = f2 + f0 * f3;
    f4 = f2;
    fpul = sh4_ftrc(f4);
    r3 = (u32)fpul;
    wr32(g + 0x1bcu, r3);
    r2 = rd32(sp);
    r2 = r2 + r3;
    wr32(sp, r2);

    /* 8c011694(r4 = sp+0x9c, r5 = sp+0x44, r6 = sp+4 word, r7 = r2) */
    ca = make_args(sp, sp + 0x9cu, sp + 0x44u, rd32(sp + 0x4u), r2);
    (void)tc_call(0x8c011694, &ca);

    r2 = rd32(g + 0x1bcu);
    f2 = rdf32(0x8c01264cu);
    fpul = (s32)r2;
    r2 = rd32(sp);
    f3 = (f32)fpul;
    f3 = f3 * f2;
    fpul = sh4_ftrc(f3);
    r3 = (u32)fpul;
    r2 = r2 + r3;
    wr32(sp, r2);

    /* 8c011694(r4 = sp+0x20, r5 = sp+0x44, r6 = sp+4 word, r7 = r2) */
    ca = make_args(sp, sp + 0x20u, sp + 0x44u, rd32(sp + 0x4u), r2);
    (void)tc_call(0x8c011694, &ca);

    /* 8c062d38(r4 = sp+0x74, r5 = sp+0x20, r6 = sp+0x74) */
    ca = make_args(sp, sp + 0x74u, sp + 0x20u, sp + 0x74u, 0u);
    (void)tc_call(0x8c062d38, &ca);

    /* 8c011626(r4 = sp+0xc0, r5 = sp+0x74, r6 = pa+0x24) */
    ca = make_args(sp, sp + 0xc0u, sp + 0x74u, pa + 0x24u, 0u);
    (void)tc_call(0x8c011626, &ca);

    /* Copy 12 words from sp+0x9c to g+0x184. */
    for (i = 0; i < 12; i++) {
        wr32(g + 0x184u + 4u * i, rd32(sp + 0x9cu + 4u * i));
    }

    if (rd32(g + 0x23cu) == 0 && rd32(pc + 0x2b8u) == 0) {
        f3 = rdf32(0x8c01265cu);
        f2 = rdf32(sp + 0xc4u);
        f2 = f2 - f3;
        wrf32(sp + 0xc4u, f2);
    } else {
        /* 8c012a6e(r4 = sp+0x9c, r5 = sp+8 word, fr4 = const) */
        ca = make_args(sp, sp + 0x9cu, rd32(sp + 0x8u), 0u, 0u);
        ca.fr[0] = rdf32(0x8c012654u);
        (void)tc_call(0x8c012a6e, &ca);
    }

    /* 8c0610f6(r4 = sp+0x9c) */
    ca = make_args(sp, sp + 0x9cu, 0u, 0u, 0u);
    (void)tc_call(0x8c0610f6, &ca);
}
