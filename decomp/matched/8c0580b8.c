#include "tc_rt.h"

u32 fn_8c0580b8(u32 param_r5, f32 param_r7)
{
    union {
        f32 f;
        u32 u;
    } r7;
    TcArgs none = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    TcArgs a = {{0, 0, 0, 0}, {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}};
    u32 p;
    u32 a20;
    u32 g0;
    u32 m3;
    u32 n;
    u32 i;
    u32 r8;
    u32 base;
    u32 v;
    u32 rv;
    s32 t;
    f32 tmp;
    f32 rr;
    f32 fr0;
    f32 fr1;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 fr6;
    f32 stk0;
    f32 stk4;
    f32 stk8;
    f32 stk0c;
    f32 stk10;
    f32 stk18;
    f32 stk1c;

    r7.f = param_r7;

    a20 = tc_call(rd32(0x8c0fc468), &none);
    g0 = rd32(0x8c0a77f8);
    fr3 = rdf32(0x8c058120);
    fr2 = rdf32(0x8c0fc430);
    fr2 = fr2 + fr3;
    fr1 = rdf32(0x8c0fcdf8);
    t = sh4_ftrc(fr2);
    fr2 = (f32)t;
    fr2 = fr2 / fr1;
    t = sh4_ftrc(fr2);

    a.r[0] = param_r5;
    a.r[1] = 0x8c0a092c;
    a.r[2] = (u32)t;
    a.r[3] = r7.u;
    p = tc_call(0x8c06e6f0, &a);
    if (p == 0) {
        return 0;
    }

    m3 = rd32(p + 0xc);
    fr4 = rdf32(0x8c05820c);
    fr3 = (f32)(s32)m3;
    if ((s32)m3 < 0) {
        fr3 = fr3 + 4294967296.0f;
    }
    n = rd32(p + 8);
    fr0 = rdf32(0x8c0fcdf8);
    fr5 = fr4;
    tmp = fr0 * fr3;
    fr5 = tmp + fr5;
    fr3 = (f32)(s32)n;
    if ((s32)n < 0) {
        fr3 = fr3 + 4294967296.0f;
    }
    fr2 = (f32)(s32)(n - 1);
    if ((s32)(n - 1) < 0) {
        fr2 = fr2 + 4294967296.0f;
    }

    fr1 = fr5;
    fr0 = rdf32(0x8c058214);
    fr2 = fr2 * fr0;
    fr0 = rdf32(0x8c0fcdfc);
    tmp = fr0 * fr3;
    fr2 = tmp + fr2;
    fr3 = fr4;
    fr4 = fr2;
    fr4 = fr4 + fr3;
    fr2 = rdf32(0x8c0fc430);
    fr3 = rdf32(0x8c058218);
    fr1 = fr1 * fr3;
    fr2 = fr2 * fr3;
    fr2 = fr2 - fr1;
    fr1 = fr4;
    fr3 = fr2;
    fr5 = fr5 + fr3;
    stk8 = fr2;
    stk0c = fr5;
    fr3 = rdf32(0x8c058218);
    fr2 = rdf32(0x8c0fc434);
    fr1 = fr1 * fr3;
    fr2 = fr2 * fr3;
    fr2 = fr2 - fr1;
    fr3 = fr2;
    stk0 = fr2;
    fr4 = fr4 + fr3;
    stk10 = fr4;

    if (a20 != 0) {
        tc_call(rd32(0x8c0fc464), &none);
    }
    wr32(0x8c0a77f8, 1);
    r8 = 0;
    fr3 = 1.0f;
    fr2 = stk10;
    fr3 = -fr3;
    fr2 = fr2 + fr3;
    stk18 = fr2;
    fr0 = stk0;
    fr1 = rdf32(0x8c058224);
    fr0 = fr0 + fr1;
    stk1c = fr0;

L81e8:
    tc_call(0x8c04f1fe, &none);
    if (r7.u != 0) {
        goto L8236;
    }
    a.r[0] = 0xffffffff;
    rv = tc_call(0x8c081370, &a);
    if (rv == 0) {
        r8 = 1;
    } else if (r8 != 0) {
        goto L82f2;
    }

L8236:
    rv = tc_call(rd32(0x8c0fc460), &none);
    if (rv == 0) {
        goto L81e8;
    }

    a.r[0] = 0x8c0fc51c;
    tc_call(0x8c0553fc, &a);
    a.r[0] = 0xffffffff;
    a.fr[0] = stk8;
    a.fr[1] = stk0;
    a.fr[2] = stk0c;
    a.fr[3] = stk10;
    a.fr[4] = rdf32(0x8c0a77a0);
    tc_call(0x8c073e28, &a);
    a.r[0] = 0x8c0fc59c;
    tc_call(0x8c0553fc, &a);

    fr5 = stk0;
    fr6 = stk0c;
    fr3 = 1.0f;
    fr2 = 1.0f;
    fr5 = fr5 + fr2;
    fr3 = -fr3;
    fr6 = fr6 + fr3;
    fr4 = stk8;
    fr4 = fr4 + fr2;
    a.r[0] = 0x7f0000c0;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = stk18;
    tc_call(0x8c0512d0, &a);

    wr32(0x8c0a7844, 0xffffffff);
    wr32(0x8c0a7848, 0xffffffff);
    i = 0;
    stk4 = stk1c;
    n = rd32(p + 8);
    if (i >= n) {
        goto L82e6;
    }

L82a4:
    base = rd32(p + 4);
    v = rd32(base + i * 4);
    fr2 = rdf32(0x8c0fc430);
    fr3 = rdf32(0x8c058344);
    rr = fr2 * fr3;
    a.r[0] = v;
    fr0 = tc_callf(0x8c056224, &a);
    fr3 = rdf32(0x8c058344);
    fr0 = fr0 * fr3;
    fr4 = rr - fr0;
    a.r[0] = v;
    a.fr[0] = fr4;
    a.fr[1] = stk4;
    tc_call(0x8c055e9a, &a);
    fr3 = rdf32(0x8c058350);
    fr2 = stk4;
    i = i + 1;
    fr2 = fr2 + fr3;
    stk4 = fr2;
    n = rd32(p + 8);
    if (i < n) {
        goto L82a4;
    }

L82e6:
    tc_call(rd32(0x8c0fc464), &none);
    goto L81e8;

L82f2:
    wr32(0x8c0a77f8, g0);
    if (a20 != 0) {
        tc_call(rd32(0x8c0fc460), &none);
    }
    a.r[0] = p;
    tc_call(0x8c06e926, &a);
    return 1;
}
