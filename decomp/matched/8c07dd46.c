#include "tc_rt.h"

static TcArgs mk_args(u32 r4, u32 r5, u32 r6, u32 r7, u32 sp)
{
    TcArgs a;
    u32 i;

    a.r[0] = r4;
    a.r[1] = r5;
    a.r[2] = r6;
    a.r[3] = r7;
    for (i = 0; i < 8u; i++) {
        a.fr[i] = 0.0f;
        a.s[i] = rd32(sp + 4u * i);
    }
    for (i = 0; i < 4u; i++) {
        a.rlo[i] = 0u;
    }
    return a;
}

s32 fn_8c07dd46(u32 param_r4, u32 param_r5, s32 param_r6, u32 param_r7, u32 param_6)
{
    const u32 sp = 0x8cffdfd0u; /* r15 after the prologue: 0x8cffe000 - 0x30 */
    u32 r6v = (u32)param_r6;
    u32 r7v = param_r7;
    u32 r8 = 0u;
    u32 r9 = 0u;
    u32 r12 = 0u;
    u32 r13 = 0u;
    u32 r1 = 0u;
    u32 r3 = 0u;
    u32 cnt = 0u;
    u32 g = 0u;
    TcArgs args;
    f32 fa = 0.0f;
    f32 fb = 0.0f;
    f32 fc = 0.0f;
    f32 t = 0.0f;
    f32 f0 = 0.0f;
    f32 f1 = 0.0f;
    f32 f2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;
    f32 f5 = 0.0f;
    f32 f6 = 0.0f;
    f32 f7 = 0.0f;
    f32 f8 = 0.0f;
    f32 f9 = 0.0f;
    f32 f10 = 0.0f;

    /* prologue spills of the arguments into the frame */
    wr32(sp + 4u, param_r5);
    wr32(sp + 0u, (u32)param_r6);
    wr32(sp + 8u, param_r7);

    /* copy the 12-byte record at r4 to r4 + 12*r6 */
    r13 = param_r4;
    r3 = rd32(sp + 0u);
    r1 = rd32(r13 + 4u);
    {
        u32 r2 = r3;
        r3 = r3 << 1;
        r3 = r3 + r2;
        r2 = rd32(r13);
        r3 = r3 << 2;
        r3 = r3 + r13;
        wr32(r3, r2);
        wr32(r3 + 4u, r1);
        r2 = rd32(r13 + 8u);
        wr32(r3 + 8u, r2);
    }

    /* call 1: 0x8c0612cc(r7, param_6) */
    args = mk_args(rd32(sp + 8u), param_6, r6v, r7v, sp);
    fa = tc_callf(0x8c0612ccu, &args);
    wrf32(sp + 0x0cu, fa);

    r8 = 0u;
    r9 = rd32(sp + 4u);
    r12 = r13;

    /* call 2: 0x8c0612cc(param_r4, param_6) */
    args = mk_args(r13, param_6, r6v, r7v, sp);
    fb = tc_callf(0x8c0612ccu, &args);
    wrf32(sp + 0x10u, fb);
    /* fcmp/gt fr3,fr0 ; movt ; add #-1 ; neg  => r13 = 1 - (fb > fa) */
    r13 = (fb > fa) ? 0u : 1u;

    cnt = rd32(sp + 0u);

    for (;;) {
        wr32(sp + 8u, cnt);
        if (!((s32)cnt > 0)) {
            break;
        }

        /* loop body (0x8c07dda4) */
        r1 = r12 + 12u;
        wr32(sp + 0u, r1);
        args = mk_args(r1, param_6, r6v, r7v, sp);
        fc = tc_callf(0x8c0612ccu, &args);

        /* fcmp/gt fr3,fr11 ; movt r0 ; xor #1,r0 */
        g = (fc > fa) ? 0u : 1u;
        wr32(sp + 4u, g);

        /* bt/s: if r13 == 0 skip the record copy */
        if (r13 != 0u) {
            r3 = rd32(r12);
            r8 = r8 + 1u;
            r1 = rd32(r12 + 4u);
            wr32(r9, r3);
            wr32(r9 + 4u, r1);
            r3 = rd32(r12 + 8u);
            wr32(r9 + 8u, r3);
            r9 = r9 + 12u;
        }

        /* cmp/eq r3,r13: skip the blend block when r13 == flag g */
        if (r13 != rd32(sp + 4u)) {
            u32 r4x;
            u32 r5x;

            r4x = rd32(sp + 0u);
            r5x = r12;
            f7 = rdf32(r5x);
            r5x = r5x + 4u;
            f9 = rdf32(r4x);
            r4x = r4x + 4u;
            r6v = r9;
            f6 = rdf32(r5x);
            r5x = r5x + 4u;
            r7v = r9;
            f8 = rdf32(r4x);
            r4x = r4x + 4u;
            f9 = f9 - f7;
            f4 = rdf32(r5x);
            r6v = r6v + 8u;
            f5 = rdf32(r4x);
            f8 = f8 - f6;
            r4x = r12;
            r5x = r7v;
            f5 = f5 - f4;
            r5x = r5x + 8u;
            wrf32(r6v, f5);
            r6v = r6v - 4u;
            wrf32(r6v, f8);
            r6v = r7v;
            wrf32(r7v, f9);

            f3 = rdf32(sp + 0x0cu);
            f2 = rdf32(sp + 0x10u);
            f1 = rdf32(sp + 0x10u);
            f2 = f2 - f3;
            f9 = rdf32(r4x);
            r4x = r4x + 4u;
            f1 = f1 - fc;
            f10 = f2;
            f10 = f10 / f1;
            f6 = rdf32(r6v);
            r6v = r6v + 4u;
            r8 = r8 + 1u;
            f8 = rdf32(r4x);
            r4x = r4x + 4u;
            r9 = r9 + 12u;
            f7 = rdf32(r6v);
            r6v = r6v + 4u;
            f5 = rdf32(r4x);
            f4 = rdf32(r6v);

            f0 = f10;
            t = f0 * f7;
            f8 = t + f8;
            t = f0 * f4;
            f5 = t + f5;
            t = f0 * f6;
            f9 = t + f9;

            wrf32(r5x, f5);
            r5x = r5x - 4u;
            wrf32(r5x, f8);
            wrf32(r7v, f9);

            r13 = rd32(sp + 4u);
        }

        /* 0x8c07de36 */
        wrf32(sp + 0x10u, fc);
        r12 = rd32(sp + 0u);
        cnt = rd32(sp + 8u) - 1u;
    }

    return (s32)r8;
}
