#include "tc_rt.h"

/* 8c061e80's transpose: the 3x3 in fr1..fr9 moved to columns, fourth lanes cleared. */
static void transpose(void)
{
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
}

static void transform(void)
{
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
}

/* Calls 8c061db0 with PR set to 8c061ee4: 8c061db0 returns into the code below, which calls 8c061a7c(param_r5),
 * transposes and transforms twice (the second time in 8c061e54's tail at 8c061e80) and returns for this function. */
void fn_8c061ec4(u32 param_r5)
{
    TcArgs args = { { 0 } };
    f32 s12 = sh4_fr(12);
    f32 s13 = sh4_fr(13);
    f32 s14 = sh4_fr(14);
    f32 s15 = sh4_fr(15);

    tc_call(0x8c061db0u, &args);
    /* control: the continuation's first frchg (8c061ee4) left out */
    args.r[0] = param_r5;
    tc_call(0x8c061a7cu, &args);
    transpose();
    sh4_frchg();
    transform();
    sh4_frchg();
    transpose();
    transform();
    sh4_frchg();
    sh4_set_fr(15, s15);
    sh4_set_fr(14, s14);
    sh4_set_fr(13, s13);
    sh4_set_fr(12, s12);
}
