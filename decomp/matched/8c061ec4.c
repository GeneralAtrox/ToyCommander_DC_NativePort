#include "tc_rt.h"

void fn_8c061ec4(u32 param_r5)
{
    TcArgs args = {0};

    /* 8c061ec4..8c061ed2: push fr12, fr13, fr14, fr15 (r15 = 0x8cffe000 at entry, FPSCR.SZ = 0) */
    wrf32(0x8cffdffcu, sh4_fr(12));
    wrf32(0x8cffdff8u, sh4_fr(13));
    wrf32(0x8cffdff4u, sh4_fr(14));
    wrf32(0x8cffdff0u, sh4_fr(15));

    /* 8c061ed0: bra 0x8c061db0 with PR = 0x8c061ee4, so the callee returns to LAB_8c061ee4 */
    args.r[1] = param_r5;
    tc_callf(0x8c061db0u, &args);

    /* LAB_8c061ee4 */
    sh4_frchg();
    args.r[0] = param_r5; /* 8c061ee8: mov r5,r4 (bsr delay slot) */
    tc_call(0x8c061a7cu, &args);

    /* 8c061eea..8c061f0a: register shuffle, fldi0, frchg, ftrv x3; the bra delay slot frchg follows */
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
    sh4_frchg();
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
    sh4_frchg();

    /* LAB_8c061e80 (shared tail): same register shuffle, ftrv x3 on the current bank, then frchg */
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

    /* 8c061ea0..8c061ea8: pop fr15, fr14, fr13, fr12 (last one in the jmp delay slot), then jmp @r2 = return */
    sh4_set_fr(15, rdf32(0x8cffdff0u));
    sh4_set_fr(14, rdf32(0x8cffdff4u));
    sh4_set_fr(13, rdf32(0x8cffdff8u));
    sh4_set_fr(12, rdf32(0x8cffdffcu));
}
