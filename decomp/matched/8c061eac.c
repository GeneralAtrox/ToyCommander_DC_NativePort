#include "tc_rt.h"

void fn_8c061eac(u32 param_r4)
{
    TcArgs args = {0};
    u32 r15 = 0x8cffe000u;

    /* 8c061eae..8c061eb8: push fr12, fr13, fr14 in FR=0, frchg, push fr15 in FR=1 */
    r15 -= 4;
    wrf32(r15, sh4_fr(12));
    r15 -= 4;
    wrf32(r15, sh4_fr(13));
    r15 -= 4;
    wrf32(r15, sh4_fr(14));
    sh4_frchg();
    r15 -= 4;
    wrf32(r15, sh4_fr(15));

    /* 8c061eba: bra 8c0613cc with PR = 8c061e60, so the callee returns into the tail below */
    args.r[0] = param_r4;
    (void)tc_callf(0x8c0613cc, &args);

    /* shared tail at 8c061e60: 8c061e60 frchg, 8c061e62..8c061e9c (the same 15-instruction block twice), 8c061e9e frchg */
    sh4_frchg();
    sh4_set_fr(11, sh4_fr(6));
    sh4_set_fr(7, sh4_fr(2));
    sh4_set_fr(3, sh4_fr(1));
    sh4_set_fr(6, sh4_fr(9));
    sh4_set_fr(2, sh4_fr(8));
    sh4_set_fr(1, sh4_fr(4));
    sh4_set_fr(9, sh4_fr(11));
    sh4_set_fr(8, sh4_fr(7));
    sh4_set_fr(4, sh4_fr(3));
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_set_fr(11, sh4_fr(6));
    sh4_set_fr(7, sh4_fr(2));
    sh4_set_fr(3, sh4_fr(1));
    sh4_set_fr(6, sh4_fr(9));
    sh4_set_fr(2, sh4_fr(8));
    sh4_set_fr(1, sh4_fr(4));
    sh4_set_fr(9, sh4_fr(11));
    sh4_set_fr(8, sh4_fr(7));
    sh4_set_fr(4, sh4_fr(3));
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(3, 0.0f);
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_frchg();

    /* 8c061ea0..8c061ea8: pop fr15, fr14, fr13, fr12 in FR=1; jmp @r2 is the return to the caller */
    sh4_set_fr(15, rdf32(r15));
    r15 += 4;
    sh4_set_fr(14, rdf32(r15));
    r15 += 4;
    sh4_set_fr(13, rdf32(r15));
    r15 += 4;
    sh4_set_fr(12, rdf32(r15));
    r15 += 4;
}
