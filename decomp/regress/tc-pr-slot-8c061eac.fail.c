#include "tc_rt.h"

static void transpose_transform(void)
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
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
}

/* Broken control: the continuation's frchg at 8c061e60 (the bsr delay slot it returns to) left out.
 * Loads XMTRX from the matrix at param_r4 (8c0613cc) with PR set to 8c061e60, inside 8c061e54: the callee returns
 * into 8c061e54's delay-slot frchg and its two transpose-and-transform passes, which return for this function. */
void fn_8c061eac(u32 param_r4)
{
    TcArgs args = { { 0 } };
    f32 s12 = sh4_fr(12);
    f32 s13 = sh4_fr(13);
    f32 s14 = sh4_fr(14);
    f32 s15;

    sh4_frchg();
    s15 = sh4_fr(15); /* fmov.s fr15,@-r15 comes after the frchg: it saves the entry xf15 */
    args.r[0] = param_r4;
    tc_call(0x8c0613ccu, &args);
    transpose_transform();
    transpose_transform();
    sh4_frchg();
    sh4_set_fr(15, s15);
    sh4_set_fr(14, s14);
    sh4_set_fr(13, s13);
    sh4_set_fr(12, s12);
}
