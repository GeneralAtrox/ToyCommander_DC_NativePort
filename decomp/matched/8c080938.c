#include "tc_rt.h"

static u32 call_gen(u32 target, u32 r4v, u32 r5v, u32 r6v)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.r[2] = r6v;
    return tc_call(target, &a);
}

static u32 call_68a(u32 r4v, u32 r5v, f32 fr4v)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.fr[0] = fr4v;
    return tc_call(0x8c07f68au, &a);
}

static u32 call_73c(u32 r4v, u32 r5v, u32 r6v, u32 r7v, u32 s0v, f32 fr4v, f32 fr5v, f32 fr6v)
{
    TcArgs a = {{0u, 0u, 0u, 0u}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}, {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u}, {0u, 0u, 0u, 0u}};
    a.r[0] = r4v;
    a.r[1] = r5v;
    a.r[2] = r6v;
    a.r[3] = r7v;
    a.fr[0] = fr4v;
    a.fr[1] = fr5v;
    a.fr[2] = fr6v;
    a.s[0] = s0v;
    return tc_call(0x8c07f73cu, &a);
}

void fn_8c080938(u32 param_r4, u32 param_r5, u32 param_r6, u32 param_r7, u32 param_s0, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    u32 r0 = 0u;
    u32 r1 = 0u;
    u32 r2 = 0u;
    u32 r3 = 0u;
    u32 r4 = param_r4;
    u32 r5 = param_r5;
    u32 r6 = param_r6;
    u32 r7 = param_r7;
    u32 r15 = 0x8cffe000u;
    u32 s0v = 0u;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;
    f32 fr6 = param_fr6;
    f32 fr7 = param_fr7;

    (void)param_s0;

    /* 8c080938: sts.l PR,@-r15 (PR not modelled); add #-212,r15 */
    r15 = r15 - 4u;
    r0 = 0xffffff2cu;
    r15 = r15 + r0;

    /* 8c08093e .. 8c08096e: spill the arguments into the frame */
    r2 = 204u;
    r3 = 208u;
    r2 = r2 + r15;
    r0 = 208u;
    r3 = r3 + r15;
    wr32(r3, r4);
    wr32(r2, r5);
    r2 = 196u;
    r3 = 200u;
    r2 = r2 + r15;
    r3 = r3 + r15;
    wr32(r3, r6);
    wrf32(r2, fr4);
    r2 = 188u;
    r3 = 192u;
    r2 = r2 + r15;
    r3 = r3 + r15;
    wrf32(r3, fr5);
    wr32(r2, r7);
    r2 = 180u;
    r3 = 184u;
    r2 = r2 + r15;
    r3 = r3 + r15;
    wrf32(r3, fr6);
    wrf32(r2, fr7);

    /* 8c080970 .. 8c08097a */
    r2 = 0x8c0a0ee4u;
    r3 = rd32(r15 + r0);
    r0 = 0x18u;
    fr3 = rdf32(r2);
    fr3 = -fr3;
    wrf32(r3 + r0, fr3);

    /* call 1: 8c080988 jsr 8c07f6c4 */
    r0 = 204u;
    r6 = rd32(r15 + r0);
    r4 = r15;
    r0 = 200u;
    r5 = rd32(r15 + r0);
    r4 = r4 + 0x60u;
    r0 = call_gen(0x8c07f6c4u, r4, r5, r6);

    /* call 2: 8c080998 jsr 8c07f6c4 */
    r0 = 188u;
    r4 = r15;
    r6 = rd32(r15 + r0);
    r0 = 216u;
    r5 = rd32(r15 + r0);
    r4 = r4 + 0x54u;
    r0 = call_gen(0x8c07f6c4u, r4, r5, r6);

    /* call 3: 8c0809a4 jsr 8c062310 */
    r4 = 144u;
    r5 = r15;
    r5 = r5 + 0x60u;
    r4 = r4 + r15;
    r0 = call_gen(0x8c062310u, r4, r5, r6);

    /* call 4: 8c0809b0 jsr 8c062310 */
    r5 = r15;
    r4 = r15;
    r5 = r5 + 0x54u;
    r4 = r4 + 0x6cu;
    r0 = call_gen(0x8c062310u, r4, r5, r6);

    /* call 5: 8c0809d6 jsr 8c07f73c */
    r0 = 216u;
    r6 = 172u;
    r2 = rd32(r15 + r0);
    r0 = 184u;
    r15 = r15 - 4u;
    wr32(r15, r2);
    fr5 = rdf32(r15 + r0);
    r6 = r6 + r15;
    r0 = 188u;
    fr6 = 1.0f;
    fr4 = rdf32(r15 + r0);
    r0 = 192u;
    r7 = rd32(r15 + r0);
    r0 = 208u;
    fr6 = -fr6;
    r5 = rd32(r15 + r0);
    r0 = 212u;
    r4 = rd32(r15 + r0);
    s0v = rd32(r15);
    r0 = call_73c(r4, r5, r6, r7, s0v, fr4, fr5, fr6);
    r15 = r15 + 4u;
    if (r0 == 0u) goto L_e4;
    goto L_epi;

L_e4:
    /* 8c0809e4 */
    r0 = 216u;
    r5 = 172u;
    r3 = rd32(r15 + r0);
    r15 = r15 - 4u;
    wr32(r15, r3);
    r4 = r15;
    r5 = r5 + r15;
    r4 = r4 + 0x4cu;
    r0 = call_gen(0x8c07f670u, r4, r5, r6);
    r6 = r0;
    r0 = 204u;
    r5 = rd32(r15 + r0);
    r0 = 212u;
    fr6 = 1.0f;
    r4 = rd32(r15 + r0);
    r0 = 192u;
    r7 = rd32(r15 + r0);
    r0 = 188u;
    fr4 = rdf32(r15 + r0);
    r0 = 184u;
    fr5 = rdf32(r15 + r0);
    fr6 = -fr6;
    s0v = rd32(r15);
    r0 = call_73c(r4, r5, r6, r7, s0v, fr4, fr5, fr6);
    r15 = r15 + 4u;
    if (r0 == 0u) goto L_a1e;
    goto L_epi;

L_a1e:
    /* 8c080a1e */
    r0 = 200u;
    r6 = 136u;
    r3 = rd32(r15 + r0);
    r0 = 196u;
    r15 = r15 - 4u;
    wr32(r15, r3);
    fr5 = rdf32(r15 + r0);
    r6 = r6 + r15;
    r0 = 200u;
    fr4 = rdf32(r15 + r0);
    r0 = 208u;
    fr6 = 1.0f;
    r7 = rd32(r15 + r0);
    r0 = 192u;
    r5 = rd32(r15 + r0);
    r0 = 212u;
    r4 = rd32(r15 + r0);
    s0v = rd32(r15);
    r0 = call_73c(r4, r5, r6, r7, s0v, fr4, fr5, fr6);
    r15 = r15 + 4u;
    if (r0 == 0u) goto L_a4c;
    goto L_epi;

L_a4c:
    /* 8c080a4c */
    r0 = 200u;
    r5 = 136u;
    r3 = rd32(r15 + r0);
    r15 = r15 - 4u;
    wr32(r15, r3);
    r4 = r15;
    r5 = r5 + r15;
    r4 = r4 + 0x4cu;
    r0 = call_gen(0x8c07f670u, r4, r5, r6);
    r6 = r0;
    r0 = 220u;
    r5 = rd32(r15 + r0);
    r0 = 212u;
    r4 = rd32(r15 + r0);
    r0 = 208u;
    r7 = rd32(r15 + r0);
    r0 = 200u;
    fr4 = rdf32(r15 + r0);
    r0 = 196u;
    fr5 = rdf32(r15 + r0);
    fr6 = 1.0f;
    s0v = rd32(r15);
    r0 = call_73c(r4, r5, r6, r7, s0v, fr4, fr5, fr6);
    r15 = r15 + 4u;
    if (r0 == 0u) goto L_a84;
    goto L_epi;

L_a84:
    /* 8c080a84: counter = 0x8000 at @(0x44,r15); then 8c080d9a */
    r3 = 0x8000u;
    r0 = 0x44u;
    wr32(r15 + r0, r3);
    goto L_d9a;

L_ac4:
    /* 8c080ac4: loop body */
    r0 = 0x44u;
    r3 = r15;
    r2 = rd32(r15 + r0);
    r1 = r15;
    r5 = 156u;
    r1 = r1 + 4u;
    r4 = r15;
    r5 = r5 + r15;
    sh4_fsca(r2, &fr0, &fr1);
    wrf32(r3, fr0);
    wrf32(r1, fr1);
    fr4 = rdf32(r15);
    r4 = r4 + 0x48u;
    r0 = call_68a(r4, r5, fr4);
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = 8u;
    r5 = 148u;
    r4 = r15;
    fr4 = rdf32(r15 + r0);
    r5 = r5 + r15;
    r4 = r4 + 0x3cu;
    r0 = call_68a(r4, r5, fr4);
    r4 = r15;
    r5 = r0;
    r4 = r4 + 0x3cu;
    r6 = rd32(r15);
    r15 = r15 + 4u;
    r0 = call_gen(0x8c07f6a4u, r4, r5, r6);
    r0 = 196u;
    r5 = r15;
    r4 = r15;
    fr3 = rdf32(r15 + r0);
    r5 = r5 + 0x38u;
    r0 = 192u;
    fr4 = rdf32(r15 + r0);
    fr4 = fr4 - fr3;
    r4 = r4 + 0x2cu;
    r0 = call_68a(r4, r5, fr4);
    r5 = r15;
    r6 = r15;
    r4 = r15;
    r6 = r6 + 0x2cu;
    r5 = r5 + 0x60u;
    r4 = r4 + 0x20u;
    r0 = call_gen(0x8c07f6a4u, r4, r5, r6);
    r5 = r15;
    r6 = r15;
    r4 = r15;
    r6 = r6 + 0x38u;
    r5 = r5 + 0x60u;
    r4 = r4 + 0x48u;
    r0 = call_gen(0x8c07f706u, r4, r5, r6);
    r5 = r15;
    r4 = r15;
    r6 = r0;
    r5 = r5 + 0x20u;
    r4 = r4 + 0x14u;
    r0 = call_gen(0x8c07f706u, r4, r5, r6);
    r4 = r15;
    r5 = r0;
    r4 = r4 + 0x14u;
    (void)call_gen(0x8c0612f4u, r4, r5, 0u);
    r0 = 196u;
    r5 = r15;
    r4 = r15;
    fr4 = rdf32(r15 + r0);
    r5 = r5 + 0x38u;
    r4 = r4 + 0x8u;
    r0 = call_68a(r4, r5, fr4);
    r0 = 216u;
    r2 = rd32(r15 + r0);
    r0 = 212u;
    r15 = r15 - 4u;
    wr32(r15, r2);
    r6 = r15;
    r6 = r6 + 0x18u;
    r15 = r15 - 4u;
    wr32(r15, r6);
    r5 = rd32(r15 + r0);
    r6 = r15;
    r6 = r6 + 0x10u;
    r4 = r15;
    r4 = r4 + 0x50u;
    r0 = call_gen(0x8c07f6a4u, r4, r5, r6);
    r5 = r0;
    r0 = 216u;
    r4 = rd32(r15 + r0);
    r0 = 192u;
    r6 = rd32(r15);
    r15 = r15 + 4u;
    fr6 = 1.0f;
    r7 = rd32(r15 + r0);
    r0 = 188u;
    fr4 = rdf32(r15 + r0);
    r0 = 184u;
    fr5 = rdf32(r15 + r0);
    fr6 = -fr6;
    s0v = rd32(r15);
    r0 = call_73c(r4, r5, r6, r7, s0v, fr4, fr5, fr6);
    r15 = r15 + 4u;
    if (r0 == 0u) goto L_ba2;
    goto L_epi;

L_ba2:
    /* 8c080ba2 */
    r5 = r15;
    r6 = r15;
    r4 = r15;
    r6 = r6 + 0x2cu;
    r5 = r5 + 0x60u;
    r4 = r4 + 0x20u;
    r0 = call_gen(0x8c07f6c4u, r4, r5, r6);
    r6 = r15;
    r6 = r6 + 0x20u;
    r15 = r15 - 4u;
    wr32(r15, r6);
    r5 = r15;
    r6 = r15;
    r4 = r15;
    r6 = r6 + 0x3cu;
    r5 = r5 + 0x64u;
    r4 = r4 + 0x4cu;
    r0 = call_gen(0x8c07f706u, r4, r5, r6);
    r4 = r15;
    r5 = r0;
    r4 = r4 + 0x18u;
    r6 = rd32(r15);
    r15 = r15 + 4u;
    r0 = call_gen(0x8c07f706u, r4, r5, r6);
    r4 = r15;
    r5 = r0;
    r4 = r4 + 0x14u;
    (void)call_gen(0x8c0612f4u, r4, r5, 0u);
    r0 = 216u;
    r3 = rd32(r15 + r0);
    r0 = 212u;
    r15 = r15 - 4u;
    wr32(r15, r3);
    r6 = r15;
    r6 = r6 + 0x18u;
    r15 = r15 - 4u;
    wr32(r15, r6);
    r5 = rd32(r15 + r0);
    r6 = r15;
    r6 = r6 + 0x10u;
    r4 = r15;
    r4 = r4 + 0x50u;
    r0 = call_gen(0x8c07f6c4u, r4, r5, r6);
    r5 = r0;
    r0 = 216u;
    r4 = rd32(r15 + r0);
    r0 = 192u;
    r6 = rd32(r15);
    r15 = r15 + 4u;
    fr6 = 1.0f;
    r7 = rd32(r15 + r0);
    r0 = 188u;
    fr4 = rdf32(r15 + r0);
    r0 = 184u;
    fr5 = rdf32(r15 + r0);
    fr6 = -fr6;
    s0v = rd32(r15);
    r0 = call_73c(r4, r5, r6, r7, s0v, fr4, fr5, fr6);
    r15 = r15 + 4u;
    if (r0 == 0u) goto L_c20;
    goto L_epi;

L_c20:
    /* 8c080c20 */
    r5 = r15;
    r4 = r15;
    fr4 = rdf32(r15);
    r5 = r5 + 0x78u;
    r4 = r4 + 0x48u;
    r0 = call_68a(r4, r5, fr4);
    r15 = r15 - 4u;
    wr32(r15, r0);
    r0 = 8u;
    r5 = r15;
    fr4 = rdf32(r15 + r0);
    r4 = r15;
    r5 = r5 + 0x70u;
    r4 = r4 + 0x3cu;
    r0 = call_68a(r4, r5, fr4);
    r4 = r15;
    r5 = r0;
    r4 = r4 + 0x3cu;
    r6 = rd32(r15);
    r15 = r15 + 4u;
    r0 = call_gen(0x8c07f6a4u, r4, r5, r6);
    r0 = 184u;
    r5 = r15;
    r4 = r15;
    r5 = r5 + 0x38u;
    fr3 = rdf32(r15 + r0);
    r0 = 180u;
    fr4 = rdf32(r15 + r0);
    fr4 = fr4 - fr3;
    r4 = r4 + 0x2cu;
    goto L_c8c;

L_c8c:
    /* 8c080c8c: r4 = r15+44, r5 = r15+56, fr4 = fr4 - fr3 set above */
    r0 = call_68a(r4, r5, fr4);
    r5 = r15;
    r6 = r15;
    r4 = r15;
    r6 = r6 + 0x2cu;
    r5 = r5 + 0x54u;
    r4 = r4 + 0x20u;
    r0 = call_gen(0x8c07f6a4u, r4, r5, r6);
    r5 = r15;
    r6 = r15;
    r4 = r15;
    r6 = r6 + 0x38u;
    r5 = r5 + 0x54u;
    r4 = r4 + 0x48u;
    r0 = call_gen(0x8c07f706u, r4, r5, r6);
    r5 = r15;
    r4 = r15;
    r6 = r0;
    r5 = r5 + 0x20u;
    r4 = r4 + 0x14u;
    r0 = call_gen(0x8c07f706u, r4, r5, r6);
    r4 = r15;
    r5 = r0;
    r4 = r4 + 0x14u;
    (void)call_gen(0x8c0612f4u, r4, r5, 0u);
    r0 = 184u;
    r5 = r15;
    r4 = r15;
    fr4 = rdf32(r15 + r0);
    r5 = r5 + 0x38u;
    r4 = r4 + 0x8u;
    r0 = call_68a(r4, r5, fr4);
    r0 = 200u;
    r2 = rd32(r15 + r0);
    r0 = 196u;
    r15 = r15 - 4u;
    wr32(r15, r2);
    r6 = r15;
    r6 = r6 + 0x18u;
    r15 = r15 - 4u;
    wr32(r15, r6);
    r5 = rd32(r15 + r0);
    r6 = r15;
    r6 = r6 + 0x10u;
    r4 = r15;
    r4 = r4 + 0x50u;
    r0 = call_gen(0x8c07f6a4u, r4, r5, r6);
    r5 = r0;
    r0 = 216u;
    r4 = rd32(r15 + r0);
    r0 = 208u;
    r6 = rd32(r15);
    r15 = r15 + 4u;
    r7 = rd32(r15 + r0);
    r0 = 200u;
    fr4 = rdf32(r15 + r0);
    r0 = 196u;
    fr5 = rdf32(r15 + r0);
    fr6 = 1.0f;
    s0v = rd32(r15);
    r0 = call_73c(r4, r5, r6, r7, s0v, fr4, fr5, fr6);
    r15 = r15 + 4u;
    if (r0 != 0u) goto L_epi;

    /* 8c080d16 (fall-through from the test above) */
    r5 = r15;
    r3 = 0x8c07f6c4u;
    r6 = r15;
    r4 = r15;
    r6 = r6 + 0x2cu;
    r5 = r5 + 0x54u;
    r4 = r4 + 0x20u;
    r0 = call_gen(0x8c07f6c4u, r4, r5, r6);
    r6 = r15;
    r6 = r6 + 0x20u;
    r15 = r15 - 4u;
    wr32(r15, r6);
    r5 = r15;
    r2 = 0x8c07f706u;
    r6 = r15;
    r4 = r15;
    r6 = r6 + 0x3cu;
    r5 = r5 + 0x58u;
    r4 = r4 + 0x4cu;
    r0 = call_gen(0x8c07f706u, r4, r5, r6);
    r4 = r15;
    r5 = r0;
    r4 = r4 + 0x18u;
    r6 = rd32(r15);
    r15 = r15 + 4u;
    r0 = call_gen(0x8c07f706u, r4, r5, r6);
    r4 = r15;
    r5 = r0;
    r4 = r4 + 0x14u;
    (void)call_gen(0x8c0612f4u, r4, r5, 0u);
    r0 = 200u;
    r3 = rd32(r15 + r0);
    r0 = 196u;
    r15 = r15 - 4u;
    wr32(r15, r3);
    r6 = r15;
    r6 = r6 + 0x18u;
    r15 = r15 - 4u;
    wr32(r15, r6);
    r5 = rd32(r15 + r0);
    r6 = r15;
    r6 = r6 + 0x10u;
    r4 = r15;
    r4 = r4 + 0x50u;
    r0 = call_gen(0x8c07f6c4u, r4, r5, r6);
    r5 = r0;
    r0 = 216u;
    r4 = rd32(r15 + r0);
    r0 = 208u;
    r6 = rd32(r15);
    r15 = r15 + 4u;
    r7 = rd32(r15 + r0);
    r0 = 200u;
    fr4 = rdf32(r15 + r0);
    r0 = 196u;
    fr5 = rdf32(r15 + r0);
    fr6 = 1.0f;
    s0v = rd32(r15);
    r0 = call_73c(r4, r5, r6, r7, s0v, fr4, fr5, fr6);
    r15 = r15 + 4u;
    if (r0 != 0u) goto L_epi;

    /* 8c080d8e (fall-through from the test above): counter -= 1024 */
    r0 = 0x44u;
    r3 = 0x400u;
    r2 = rd32(r15 + r0);
    r0 = 0x44u;
    r2 = r2 - r3;
    wr32(r15 + r0, r2);

L_d9a:
    /* 8c080d9a: loop while counter != 0 */
    r0 = 0x44u;
    r1 = rd32(r15 + r0);
    if (r1 == 0u) goto L_epi;
    goto L_ac4;

L_epi:
    /* 8c080da6: epilogue (add #212,r15; lds.l @r15+,PR; rts) */
    return;
}
