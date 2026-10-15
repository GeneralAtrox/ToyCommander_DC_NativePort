#include "tc_rt.h"

static f32 f_abs(f32 x)
{
    return (x < 0.0f) ? -x : x;
}

u32 fn_8c062310(u32 param_3, u32 param_r5)
{
    /* Prologue and epilogue saves of r10-r13 and PR are not reproduced: their entry values are not inputs. */
    u32 p = param_3;
    u32 sp = 0x8cffdfe4u;
    TcArgs args = { { 0, 0, 0, 0 }, { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }, { 0, 0, 0, 0, 0, 0, 0, 0 } };
    f32 fr4;
    f32 a0;
    f32 a1;
    f32 a2;
    f32 c;
    f32 a;
    f32 b;
    f32 cc;
    f32 d;
    f32 e;
    f32 g;
    f32 t8;
    f32 t9;
    f32 t10;
    f32 t3;
    f32 t2;
    f32 t5;
    f32 t3b;

    args.r[0] = p + 0x18;
    args.r[1] = param_r5;
    tc_call(0x8c061344u, &args);

    a0 = rdf32(p + 0x18);
    wrf32(sp, a0);
    a1 = rdf32(p + 0x1c);
    a2 = rdf32(p + 0x20);
    wrf32(sp + 4, a2);
    c = rdf32(0x8c062580u);

    if (c > f_abs(a1)) {
        fr4 = -a0;
        wrf32(p + 8, fr4);
        wrf32(p + 4, 0.0f);
        wrf32(p, a2);
    } else {
        wrf32(p + 8, 0.0f);
        wrf32(p + 4, a0);
        fr4 = -a1;
        wrf32(p, fr4);
    }

    args.r[0] = p;
    args.r[1] = p;
    args.fr[0] = fr4;
    args.fr[1] = 0.0f;
    tc_call(0x8c0612f4u, &args);

    a = rdf32(p);
    b = rdf32(p + 0x18);
    cc = rdf32(p + 4);
    d = rdf32(p + 0x1c);
    e = rdf32(p + 8);
    g = rdf32(p + 0x20);

    t10 = d * a;
    t3 = d * e;
    t2 = g * cc;
    t5 = g * a;
    t8 = t3 - t2;
    t9 = b * cc;
    t3b = b * e;

    wrf32(p + 0x14, t9 - t10);
    wrf32(p + 0x10, t5 - t3b);
    wrf32(p + 0xc, t8);

    return p;
}
