#include "game.h"

/* Rearranges the basis columns held in fr1..fr11 of the current bank; fr3, fr7 and fr11 are cleared. */
static void shuffle_basis_regs(void)
{
    f32 fr1 = sh4_fr(1);
    f32 fr2 = sh4_fr(2);
    f32 fr4 = sh4_fr(4);
    f32 fr6 = sh4_fr(6);
    f32 fr8 = sh4_fr(8);
    f32 fr9 = sh4_fr(9);

    sh4_set_fr(1, fr4);
    sh4_set_fr(2, fr8);
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(4, fr1);
    sh4_set_fr(6, fr9);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(8, fr2);
    sh4_set_fr(9, fr6);
    sh4_set_fr(11, 0.0f);
}

/* Multiplies the three 4-float vectors fr0..fr11 by the XMTRX. */
static void transform_basis_regs(void)
{
    sh4_ftrv_fv(0);
    sh4_ftrv_fv(4);
    sh4_ftrv_fv(8);
}

/* Builds the look-along basis for a bank angle, leaving fr12..fr15 as they were on entry. */
void Xmtrx_LookAlongBankDir(u32 unused_r4, s32 bank_angle)
{
    f32 saved_fr12;
    f32 saved_fr13;
    f32 saved_fr14;
    f32 saved_fr15;

    (void)unused_r4;

    saved_fr12 = sh4_fr(12);
    saved_fr13 = sh4_fr(13);
    saved_fr14 = sh4_fr(14);
    saved_fr15 = sh4_fr(15);

    Xmtrx_BasisFromBankDir();
    sh4_frchg();
    Xmtrx_LoadRotZ(bank_angle);

    shuffle_basis_regs();
    sh4_frchg();
    transform_basis_regs();
    sh4_frchg();

    shuffle_basis_regs();
    transform_basis_regs();
    sh4_frchg();

    sh4_set_fr(15, saved_fr15);
    sh4_set_fr(14, saved_fr14);
    sh4_set_fr(13, saved_fr13);
    sh4_set_fr(12, saved_fr12);
}
