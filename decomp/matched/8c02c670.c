#include "tc_rt.h"

static f32 call_8c068140(f32 fr4)
{
    TcArgs a = {0};
    a.fr[0] = fr4;
    return tc_callf(0x8c068140u, &a);
}

static void call_8c029308(u32 r4, s32 r5, u32 r6, s32 r7, f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8)
{
    TcArgs a = {0};
    a.r[0] = r4;
    a.r[1] = (u32)r5;
    a.r[2] = r6;
    a.r[3] = (u32)r7;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    (void)tc_call(0x8c029308u, &a);
}

static void call_8c02855e(void)
{
    TcArgs a = {0};
    (void)tc_call(0x8c02855eu, &a);
}

static void call_8c0511a2(u32 r4, f32 fr4, f32 fr5, f32 fr6, f32 fr7, f32 fr8)
{
    TcArgs a = {0};
    a.r[0] = r4;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = fr6;
    a.fr[3] = fr7;
    a.fr[4] = fr8;
    (void)tc_call(0x8c0511a2u, &a);
}

void fn_8c02c670(u32 param_r4, s32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5, f32 param_fr6, f32 param_fr7)
{
    /* r15 = 0x8cffe000 at entry; the four saved-register pushes and the 0x24-byte frame lie below it. */
    u32 sp = 0x8cffe000u - 0x10u - 0x24u;
    u32 r12 = (u32)param_r5;
    u32 r3v = 0;
    u32 r2v = 0;
    u32 r5v = 0;
    u32 r0v = 0;
    f32 fr0 = 0.0f;
    f32 fr1 = 0.0f;
    f32 fr2 = 0.0f;
    f32 fr3 = 0.0f;
    f32 fr4 = param_fr4;
    f32 fr5 = param_fr5;
    f32 fr6 = param_fr6;
    f32 fr7 = param_fr7;
    f32 fr8 = 0.0f;

    wrf32(sp + 0x8, fr6);
    wr32(sp + 0x1c, param_r4);
    wrf32(sp + 0x14, fr7);
    wr32(sp + 0x20, param_r6);

    /* fr3 = max(fr4, fr5), fr2 = min(fr4, fr5) */
    if (fr4 > fr5) {
        fr3 = fr4;
    } else {
        fr3 = fr5;
    }
    wrf32(sp + 0xc, fr3);
    if (fr5 > fr4) {
        fr2 = fr4;
    } else {
        fr2 = fr5;
    }

    wrf32(sp + 0x0, fr2);
    fr4 = rdf32(0x8c02c818u);
    fr0 = rdf32(0x8c02c81cu);
    fr3 = rdf32(sp + 0x14);
    fr4 = fr4 + fr0 * fr3;
    fr0 = call_8c068140(fr4);

    wrf32(sp + 0x4, fr0);
    fr8 = rdf32(0x8c02c824u);
    fr3 = rdf32(sp + 0x8);
    fr3 = fr3 + fr0;
    wrf32(sp + 0x10, fr3);
    fr2 = rdf32(sp + 0x4);
    fr6 = rdf32(sp + 0xc);
    fr5 = rdf32(sp + 0x8);
    fr6 = fr6 - fr2;
    fr4 = rdf32(sp + 0xc);
    r5v = rd32(0x8c0cd34cu);
    fr7 = fr3;
    call_8c029308(0x8c0cd33cu, (s32)r5v, 0xffffffffu, 0, fr4, fr5, fr6, fr7, fr8);

    fr6 = rdf32(sp + 0x0);
    fr8 = rdf32(0x8c02c824u);
    fr7 = rdf32(sp + 0x10);
    fr3 = rdf32(sp + 0x4);
    fr4 = rdf32(sp + 0x0);
    fr6 = fr6 + fr3;
    r5v = rd32(0x8c0cd34cu);
    fr5 = rdf32(sp + 0x8);
    call_8c029308(0x8c0cd33cu, (s32)r5v, 0xffffffffu, 0, fr4, fr5, fr6, fr7, fr8);

    fr3 = rdf32(sp + 0x4);
    fr2 = rdf32(sp + 0xc);
    fr2 = fr2 - fr3;
    wrf32(sp + 0xc, fr2);
    fr1 = rdf32(sp + 0x0);
    fr1 = fr1 + fr3;
    wrf32(sp + 0x0, fr1);

    if (r12 != 0) {
        fr4 = rdf32(0x8c02c818u);
        fr3 = rdf32(0x8c02c82cu);
        fr0 = rdf32(sp + 0x14);
        fr4 = fr4 + fr0 * fr3;
        fr0 = call_8c068140(fr4);

        r3v = rd32(sp + 0x1c);
        fr2 = rdf32(sp + 0xc);
        r2v = rd32(r3v);
        fr3 = rdf32(sp + 0x0);
        fr2 = fr2 - fr3;
        fr4 = fr0;
        fr1 = (f32)(s32)r2v;
        fr2 = fr2 - fr4;
        fr0 = (f32)(s32)r12;
        fr2 = fr2 * fr1;
        fr4 = fr2;
        fr4 = fr4 / fr0;
        fr4 = fr4 + fr3;
        fr3 = 1.0f;
        fr3 = -fr3;
        fr4 = fr4 + fr3;
        wrf32(sp + 0x18, fr4);

        fr3 = rdf32(sp + 0x4);
        fr6 = fr4;
        fr6 = fr6 + fr3;
        sp = sp - 4;
        wrf32(sp, fr6);
        fr4 = rdf32(0x8c02c818u);
        fr2 = rdf32(0x8c02c830u);
        fr0 = rdf32(sp + 0x18);
        fr4 = fr4 + fr0 * fr2;
        fr0 = call_8c068140(fr4);

        fr4 = rdf32(sp + 0x1c);
        fr5 = rdf32(sp + 0xc);
        fr6 = rdf32(sp);
        sp = sp + 4;
        fr4 = fr4 - fr0;
        r5v = rd32(0x8c0cd360u);
        fr7 = rdf32(sp + 0x10);
        fr8 = rdf32(0x8c02c83cu);
        call_8c029308(0x8c0cd350u, (s32)r5v, 0xffffffffu, 0, fr4, fr5, fr6, fr7, fr8);
        call_8c02855e();

        fr3 = rdf32(0x8c02c844u);
        fr4 = rdf32(sp + 0x10);
        fr4 = fr4 + fr3;
        fr0 = call_8c068140(fr4);
        sp = sp - 4;
        wrf32(sp, fr0);

        fr3 = rdf32(0x8c02c818u);
        fr4 = rdf32(sp + 0x1c);
        fr4 = fr4 + fr3;
        fr0 = call_8c068140(fr4);
        sp = sp - 4;
        wrf32(sp, fr0);

        fr3 = rdf32(0x8c02c848u);
        fr4 = rdf32(sp + 0x10);
        fr4 = fr4 + fr3;
        fr0 = call_8c068140(fr4);
        sp = sp - 4;
        wrf32(sp, fr0);

        fr3 = rdf32(0x8c02c818u);
        fr4 = rdf32(sp + 0xc);
        fr4 = fr4 + fr3;
        fr0 = call_8c068140(fr4);

        fr5 = rdf32(sp);
        sp = sp + 4;
        fr6 = rdf32(sp);
        sp = sp + 4;
        fr7 = rdf32(sp);
        sp = sp + 4;
        fr4 = fr0;
        fr8 = rdf32(0x8c02c83cu);
        call_8c0511a2(0xafff6600u, fr4, fr5, fr6, fr7, fr8);

        r2v = param_r6;
        r3v = rd32(0x8c0a5a78u);
        if (r3v == r2v) {
            wr32(0x8c0d2220u, r12);
            wr32(0x8c0d221cu, param_r4);
            r0v = rd32(0x8c0a5a6cu);
            r0v = r0v | 0x2000u;
            wr32(0x8c0a5a6cu, r0v);
        }
    }
}
