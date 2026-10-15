#include "tc_rt.h"

u32 fn_8c07f1fc(u32 param_r4, u32 param_r5, u32 param_r6, f32 param_fr4, f32 param_fr5)
{
    TcArgs a = {{0u, 0u, 0u, 0u},
                {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
                {0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u},
                {0u, 0u, 0u, 0u}};
    u32 f;
    u32 p2;
    u32 p3;
    f32 A;
    f32 A2;
    f32 B;
    f32 C;
    f32 D;
    f32 E;
    f32 E2;
    f32 M;
    f32 P4;
    f32 P5;
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 d0;
    f32 d1;
    f32 d2;
    f32 t1;
    f32 t2;

    /* r15 after sts.l PR,@-r15 (PR not modelled) and add #-0x28,r15 */
    f = 0x8cffdfd4u;

    wr32(f + 0x14u, param_r4);
    wr32(f + 0x0cu, param_r5);
    wr32(f + 0x18u, param_r6);
    wrf32(f + 0x04u, param_fr4);
    wrf32(f + 0x10u, param_fr5);

    a.r[0] = rd32(f + 0x18u);
    (void)tc_call(0x8c063588u, &a);
    a.r[0] = rd32(f + 0x0cu);
    (void)tc_call(0x8c063606u, &a);
    A = tc_callf(0x8c061208u, &a);
    wrf32(f, A);

    p2 = rd32(f + 0x14u);
    p3 = rd32(f + 0x0cu);
    x0 = rdf32(p2);
    y0 = rdf32(p3);
    x1 = rdf32(p2 + 4u);
    y1 = rdf32(p3 + 4u);
    x2 = rdf32(p2 + 8u);
    y2 = rdf32(p3 + 8u);
    d0 = x0 - y0;
    d1 = x1 - y1;
    d2 = x2 - y2;
    wrf32(f + 0x24u, d2);
    wrf32(f + 0x20u, d1);
    wrf32(f + 0x1cu, d0);

    a.r[0] = f + 0x1cu;
    B = tc_callf(0x8c061270u, &a);

    if (0.0f > B) {
        return 0u;
    }
    A2 = rdf32(f);
    if (B > A2) {
        return 0u;
    }

    /* LAB_8c07f264 */
    P4 = rdf32(f + 0x04u);
    P5 = rdf32(f + 0x10u);
    D = P5 - P4;
    M = P4 * A2;
    t1 = B * D;
    E = t1 + M;
    wrf32(f + 0x08u, E);

    a.r[0] = f + 0x1cu;
    (void)tc_callf(0x8c061210u, &a);
    C = tc_callf(0x8c061208u, &a);

    A2 = rdf32(f);
    E2 = rdf32(f + 0x08u);
    t1 = C * A2;
    t2 = E2 * E2;
    if (t1 > t2) {
        return 0u;
    }
    return 1u;
}
