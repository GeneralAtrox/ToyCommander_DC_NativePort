#include "tc_rt.h"

u32 fn_8c062174(u32 param_1, u32 param_2, s32 param_3)
{
    u32 p;
    u32 q;
    s32 n;
    s32 t;
    f32 fv0[4];
    f32 fv4[4];
    f32 fv8[4];
    f32 fr14;
    f32 fr15;

    if (param_3 == 0) {
        return 1;
    }

    p = rd32(param_1) + 12u;
    q = rd32(param_2);
    n = param_3;

    fr15 = rdf32(0x8c0fd5fc);
    fv4[0] = rdf32(0x8c0fd5f0);
    fv4[1] = 0.0f;
    fv4[2] = -rdf32(0x8c0fd604);
    fv4[3] = 0.0f;
    fv8[0] = rdf32(0x8c0fd5f4);
    fv8[1] = -rdf32(0x8c0fd608);
    fv8[2] = 0.0f;
    fv8[3] = 0.0f;

    fv0[2] = rdf32(q);
    fv0[1] = rdf32(q + 4u);
    fv0[0] = rdf32(q + 8u);
    fv0[3] = 1.0f;
    q += 12u;
    sh4_ftrv(fv0);

    fr14 = 1.0f;
    t = ((p & 0x10u) == 0);
    if (t) {
        goto L1e6;
    }
    goto L21a;

L1e0:
    p -= 4u;
    wrf32(p, fv8[3]);
    p -= 4u;
    wrf32(p, fv4[3]);
    p += 24u;

L1e6:
    fr14 = fr14 / fv0[0];
    fv8[3] = 0.0f;
    t = (fv0[0] > fr15);
    fv4[3] = 0.0f;
    fv8[3] = sh4_fipr(fv0, fv8);
    wr32(p, 0xFFFFFFF4u);
    fv4[3] = sh4_fipr(fv0, fv4);
    wrf32(p - 12u, fv0[0]);
    fv0[2] = rdf32(q);
    fv0[1] = rdf32(q + 4u);
    fv0[0] = rdf32(q + 8u);
    q += 12u;
    wr32(p, 0xFFFFFFFFu);
    if (!t) {
        goto L20c;
    }
    fv8[3] = fv8[3] * fr14;
    wrf32(p, fr14);
    fv4[3] = fv4[3] * fr14;

L20c:
    n -= 1;
    t = (n == 0);
    sh4_ftrv(fv0);
    fr14 = 1.0f;
    if (t) {
        goto L246;
    }
    p -= 4u;
    wrf32(p, fv8[3]);
    p -= 4u;
    wrf32(p, fv4[3]);
    p += 24u;

L21a:
    fr14 = fr14 / fv0[0];
    fv8[3] = 0.0f;
    t = (fv0[0] > fr15);
    fv4[3] = 0.0f;
    fv8[3] = sh4_fipr(fv0, fv8);
    wrf32(p - 12u, fv0[0]);
    fv4[3] = sh4_fipr(fv0, fv4);
    fv0[2] = rdf32(q);
    fv0[1] = rdf32(q + 4u);
    fv0[0] = rdf32(q + 8u);
    q += 12u;
    wr32(p, 0xFFFFFFFFu);
    if (!t) {
        goto L23e;
    }
    fv8[3] = fv8[3] * fr14;
    wrf32(p, fr14);
    fv4[3] = fv4[3] * fr14;

L23e:
    n -= 1;
    sh4_ftrv(fv0);
    fr14 = 1.0f;
    if (n != 0) {
        goto L1e0;
    }

L246:
    p -= 4u;
    wrf32(p, fv8[3]);
    p -= 4u;
    wrf32(p, fv4[3]);
    q -= 12u;
    p += 12u;
    wr32(param_2, q);
    wr32(param_1, p);
    return param_1;
}
