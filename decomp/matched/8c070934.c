#include "tc_rt.h"

u32 fn_8c070934(s32 param_2, u32 param_3, u32 param_4, u32 param_r5)
{
    /* r15 after the prologue: entry 0x8cffe000, six pushes, 0x10 bytes of locals */
    u32 sp = 0x8cffdfd8u;
    u32 P = param_r5;   /* r3 = r5 */
    u32 R = param_3;    /* r6 */
    u32 Q = param_4;    /* r13 = r7 */
    f32 f0 = 0.0f;
    f32 f1 = 0.0f;
    f32 f2 = 0.0f;
    f32 f3 = 0.0f;
    f32 f4 = 0.0f;
    f32 f5 = 0.0f;
    f32 f6 = 0.0f;
    f32 f12 = 0.0f;
    f32 f13 = 0.0f;
    f32 f14 = 0.0f;
    s32 r2;
    u32 ret;
    TcArgs a = { { 0u, 0u, 0u, 0u },
                 { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                 { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u },
                 { 0u, 0u, 0u, 0u } };

    wr32(sp + 12u, (u32)param_2);

    r2 = (s32)rd32(P + 12u);
    f14 = rdf32(P + 4u);
    f12 = rdf32(P + 0u);
    f13 = rdf32(P + 8u);
    if (r2 > 0) {
        f13 = f13 * f12;
        f14 = f14 * f12;
    }

    f2 = f12;
    f3 = rdf32(0x8c0fd5f0u);
    f2 = f2 * f3;
    f3 = f14;
    f14 = f2;
    f14 = f14 - f3;
    f3 = rdf32(0x8c0fd5f4u);
    f2 = f12;
    f2 = f2 * f3;
    f3 = f13;
    f13 = f2;
    f13 = f13 - f3;
    f3 = rdf32(0x8c0fd60cu);
    f2 = rdf32(R + 0u);
    f14 = f14 * f3;
    f3 = rdf32(0x8c0fd610u);
    wrf32(sp + 0u, f2);
    f13 = f13 * f3;
    f3 = rdf32(R + 4u);
    wrf32(sp + 4u, f3);
    f3 = rdf32(R + 8u);
    wrf32(sp + 8u, f3);

    r2 = (s32)rd32(R + 12u);
    if (r2 > 0) {
        f3 = rdf32(sp + 0u);
        f2 = rdf32(sp + 4u);
        f2 = f2 * f3;
        wrf32(sp + 4u, f2);
        f1 = rdf32(sp + 8u);
        f1 = f1 * f3;
        wrf32(sp + 8u, f1);
    }

    f2 = rdf32(0x8c0fd5f0u);
    f3 = rdf32(sp + 0u);
    f1 = rdf32(sp + 4u);
    f2 = f2 * f3;
    f2 = f2 - f1;
    wrf32(sp + 4u, f2);
    f1 = rdf32(0x8c0fd5f4u);
    f1 = f1 * f3;
    f3 = rdf32(sp + 8u);
    f1 = f1 - f3;
    wrf32(sp + 8u, f1);
    f1 = rdf32(sp + 4u);
    f3 = rdf32(0x8c0fd60cu);
    f1 = f1 * f3;
    wrf32(sp + 4u, f1);
    f2 = rdf32(sp + 8u);
    f3 = rdf32(0x8c0fd610u);
    f2 = f2 * f3;
    f5 = f2;
    wrf32(sp + 8u, f2);
    f6 = rdf32(sp + 0u);
    f4 = f1;

    /* call 0x8c061216 (fr4, fr5, fr6) */
    sh4_set_fr(12, f12);
    sh4_set_fr(13, f13);
    sh4_set_fr(14, f14);
    a.r[0] = (u32)param_2;
    a.r[1] = P;
    a.r[2] = R;
    a.r[3] = Q;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    (void)tc_callf(0x8c061216u, &a);
    f12 = sh4_fr(12);
    f13 = sh4_fr(13);
    f14 = sh4_fr(14);

    r2 = (s32)rd32(Q + 12u);
    f6 = rdf32(Q + 0u);
    f4 = rdf32(Q + 4u);
    f5 = rdf32(Q + 8u);
    if (r2 > 0) {
        f5 = f5 * f6;
        f4 = f4 * f6;
    }

    f3 = rdf32(0x8c0fd5f0u);
    f2 = f4;
    f3 = f3 * f6;
    f4 = f3;
    f4 = f4 - f2;
    f3 = rdf32(0x8c0fd5f4u);
    f2 = f5;
    f3 = f3 * f6;
    f5 = f3;
    f5 = f5 - f2;
    f3 = rdf32(0x8c0fd60cu);
    f4 = f4 * f3;
    f3 = rdf32(0x8c0fd610u);
    f5 = f5 * f3;

    /* call 0x8c061260 (fr4, fr5, fr6) */
    sh4_set_fr(12, f12);
    sh4_set_fr(13, f13);
    sh4_set_fr(14, f14);
    a.r[0] = (u32)param_2;
    a.r[1] = P;
    a.r[2] = R;
    a.r[3] = Q;
    a.fr[0] = f4;
    a.fr[1] = f5;
    a.fr[2] = f6;
    f0 = tc_callf(0x8c061260u, &a);

    r2 = (s32)rd32(sp + 12u);
    f4 = f0;
    if (r2 != 0) {
        f4 = -f4;
    }

    /* fcmp/gt fr3,fr4 with fr3 = 0.0: T = (fr4 > 0), denormal operands count as zero */
    if (f4 >= 1.17549435e-38f) {
        ret = 0u;
    } else {
        ret = 1u;
    }
    return ret;
}
