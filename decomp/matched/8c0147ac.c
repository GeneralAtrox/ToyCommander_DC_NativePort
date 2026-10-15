#include "tc_rt.h"

void fn_8c0147ac(u32 param_r4, f32 param_r5, f32 param_fr4)
{
    u32 r4 = param_r4;
    u32 r5;
    u32 old;
    f32 fr2;
    f32 fr3;
    f32 fr4 = param_fr4;
    int t;

    /* r5 carries the raw bits of param_r5. Recover them through guest slot
     * r4+0x14 (written by the original below) and restore the old contents. */
    old = rd32(r4 + 0x14);
    wrf32(r4 + 0x14, param_r5);
    r5 = rd32(r4 + 0x14);
    wr32(r4 + 0x14, old);

    /* 8c0147ac: clamp fr4 into [a, b] where a = @r4, b = @(4,r4) */
    fr3 = rdf32(r4 + 4);
    t = fr4 > fr3;
    if (!t) goto L_b8;
    fr4 = rdf32(r4 + 4);
    goto L_c0;

L_b8:
    fr3 = rdf32(r4);
    t = fr3 > fr4;
    if (!t) goto L_c0;
    fr4 = rdf32(r4);

L_c0:
    fr3 = rdf32(r4 + 0xc);
    t = fr4 == fr3;
    if (!t) goto L_ce;
    if (r5 == rd32(r4 + 0x14)) return;

L_ce:
    wr32(r4 + 0x18, rd32(0x8c0a76c4u));
    fr3 = rdf32(r4 + 4);
    t = fr4 > fr3;
    if (!t) goto L_e0;
    fr3 = rdf32(r4 + 4);
    goto L_e8;

L_e0:
    fr3 = rdf32(r4);
    t = fr3 > fr4;
    if (!t) goto L_ee;
    fr3 = rdf32(r4);

L_e8:
    wrf32(r4 + 0xc, fr3);
    goto L_f2;

L_ee:
    wrf32(r4 + 0xc, fr4);

L_f2:
    fr3 = 0.0f;
    fr2 = rdf32(r4 + 0xc);
    t = fr2 == fr3;
    if (t) goto L_824;
    fr2 = rdf32(r4 + 8);
    t = fr3 > fr2;
    fr4 = fr3;
    if (!t) goto L_816;
    fr3 = 0.0f;
    fr2 = rdf32(r4 + 0xc);
    t = fr3 > fr2;
    if (t) goto L_824;
    wrf32(r4 + 8, fr4);
    goto L_824;

L_816:
    fr3 = 0.0f;
    fr2 = rdf32(r4 + 0xc);
    t = fr3 > fr2;
    if (!t) goto L_824;
    wrf32(r4 + 8, fr4);

L_824:
    fr2 = 1.0f;
    wr32(r4 + 0x14, r5);
    fr3 = (f32)(s32)r5;
    fr2 = fr2 / fr3;
    wrf32(r4 + 0x10, fr2);
    fr3 = rdf32(r4 + 8);
    fr2 = rdf32(r4 + 0xc);
    t = fr3 > fr2;
    if (!t) return;
    fr3 = rdf32(r4 + 0x10);
    fr3 = -fr3;
    wrf32(r4 + 0x10, fr3);
}
