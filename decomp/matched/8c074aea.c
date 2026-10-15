#include "tc_rt.h"

void fn_8c074aea(s32 param_r4, u32 param_r5, f32 param_fr4, f32 param_fr5)
{
    u32 r13;
    u32 f;
    u32 v;
    TcArgs a;
    f32 fr0;
    f32 fr2;
    f32 fr3;
    f32 fr4;
    f32 fr5;
    f32 prod;

    /* f = frame base: r15 at entry (0x8cffe000) minus 4 (r13 push), minus 4 (PR push), minus 0x14 */
    f = 0x8cffe000u - 0x1cu;
    r13 = (u32)param_r4;

    fr4 = param_fr4;
    fr5 = param_fr5;

    /* mov #4,r0; fmov fr4,@(r0,r15); fmov.s fr5,@r15; mov.l r5,@(0x10,r15) (delay slot, always executed) */
    wrf32(f + 4u, fr4);
    wrf32(f + 0u, fr5);
    wr32(f + 0x10u, param_r5);

    if (r13 == 0u) {
        return;
    }

    if (rd32(r13 + 0x24u) == 0u) {
        fr3 = 0.0f;
        wrf32(r13 + 0x18u, 0.0f);
        wrf32(r13 + 0x1cu, fr3);
        return;
    }

    /* call 0x8c074bc0 (r4 = r13, r5 = r15+8, r6 = r15+0xc) */
    a.r[0] = r13;
    a.r[1] = f + 8u;
    a.r[2] = f + 0xcu;
    a.r[3] = 0u;
    a.fr[0] = fr4;
    a.fr[1] = fr5;
    a.fr[2] = 0.0f;
    a.fr[3] = 0.0f;
    a.fr[4] = 0.0f;
    a.fr[5] = 0.0f;
    a.fr[6] = 0.0f;
    a.fr[7] = 0.0f;
    a.s[0] = 0u;
    a.s[1] = 0u;
    a.s[2] = 0u;
    a.s[3] = 0u;
    a.s[4] = 0u;
    a.s[5] = 0u;
    a.s[6] = 0u;
    a.s[7] = 0u;
    a.rlo[0] = 0u;
    a.rlo[1] = 0u;
    a.rlo[2] = 0u;
    a.rlo[3] = 0u;
    (void)tc_call(0x8c074bc0u, &a);

    /* literal-pool float at 0x8c074c08 */
    fr4 = rdf32(0x8c074c08u);

    v = rd32(f + 0x10u) & 0xdu;
    if (v == 1u) {
        fr0 = fr4;
        fr3 = rdf32(f + 8u);
        fr2 = rdf32(f + 4u);
        prod = fr0 * fr3;
        fr2 = fr2 + prod;
        wrf32(f + 4u, fr2);
    } else if (v == 8u) {
        fr3 = rdf32(f + 4u);
        fr2 = rdf32(f + 8u);
        fr2 = fr2 - fr3;
        wrf32(f + 4u, fr2);
    }

    v = rd32(f + 0x10u) & 0x32u;
    if (v == 2u) {
        fr2 = rdf32(f + 0u);
        fr3 = rdf32(f + 0xcu);
        fr0 = fr4;
        prod = fr0 * fr3;
        fr2 = fr2 + prod;
        wrf32(f + 0u, fr2);
    } else if (v == 0x20u) {
        fr3 = rdf32(f + 0u);
        fr2 = rdf32(f + 0xcu);
        fr2 = fr2 - fr3;
        wrf32(f + 0u, fr2);
    }

    /* fldi0 fr3; fmov.s @(4,r15),fr2; fcmp/gt fr2,fr3; bf/s; fldi1 fr5 (delay) */
    fr3 = 0.0f;
    fr2 = rdf32(f + 4u);
    fr5 = 1.0f;
    if (fr3 > fr2) {
        wrf32(f + 4u, fr3);
    }

    /* fneg fr5; fr4 = F[8] + fr5; fcmp/gt fr4,fr3 (fr3 = F[4]); fldi0 fr3 (delay) */
    fr5 = -fr5;
    fr4 = rdf32(f + 8u);
    fr3 = rdf32(f + 4u);
    fr4 = fr4 + fr5;
    if (fr3 > fr4) {
        wrf32(f + 4u, fr4);
    }
    fr3 = 0.0f;

    /* fmov.s @r15,fr2; fcmp/gt fr2,fr3 */
    fr2 = rdf32(f + 0u);
    if (fr3 > fr2) {
        wrf32(f + 0u, fr3);
    }

    /* fr3 = F[0]; fr4 = F[0xc] + fr5; fcmp/gt fr4,fr3 */
    fr3 = rdf32(f + 0u);
    fr4 = rdf32(f + 0xcu);
    fr4 = fr4 + fr5;
    if (fr3 > fr4) {
        wrf32(f + 0u, fr4);
    }

    /* r13+0x18 = F[4]; r13+0x1c = F[0] */
    fr3 = rdf32(f + 4u);
    wrf32(r13 + 0x18u, fr3);
    fr3 = rdf32(f + 0u);
    wrf32(r13 + 0x1cu, fr3);
}
