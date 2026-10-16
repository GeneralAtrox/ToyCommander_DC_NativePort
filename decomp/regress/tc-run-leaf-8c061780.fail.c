#include "tc_rt.h"

/* Control: xf14 at exit adds the loaded float p[9] alone, not p[9] + xf11 (the fr11 sum the original adds). */
void fn_8c061780(u32 param_r4)
{
    u32 p = param_r4;
    f32 s12 = sh4_fr(12);
    f32 s13 = sh4_fr(13);
    f32 s14 = sh4_fr(14);
    f32 s15 = sh4_fr(15);
    f32 f11;

    wrf32(0x8cffdffcu, s12);
    wrf32(0x8cffdff8u, s13);
    wrf32(0x8cffdff4u, s14);
    wrf32(0x8cffdff0u, s15);
    sh4_set_fr(0, rdf32(p + 32) + sh4_xf(0));
    sh4_set_fr(1, rdf32(p + 20) + sh4_xf(1));
    sh4_set_fr(2, rdf32(p + 8) + sh4_xf(2));
    sh4_set_fr(4, rdf32(p + 28) + sh4_xf(4));
    sh4_set_fr(5, rdf32(p + 16) + sh4_xf(5));
    sh4_set_fr(6, rdf32(p + 4) + sh4_xf(6));
    sh4_set_fr(8, rdf32(p + 24) + sh4_xf(8));
    sh4_set_fr(9, rdf32(p + 12) + sh4_xf(9));
    sh4_set_fr(10, rdf32(p) + sh4_xf(10));
    f11 = rdf32(p + 36) + sh4_xf(11);
    sh4_set_fr(12, sh4_xf(12) + rdf32(p + 44));
    sh4_set_fr(13, sh4_xf(13) + rdf32(p + 40));
    sh4_set_fr(14, sh4_xf(14) + rdf32(p + 36));
    sh4_set_fr(3, 0.0f);
    sh4_set_fr(7, 0.0f);
    sh4_set_fr(11, 0.0f);
    sh4_set_fr(15, 1.0f);
    sh4_frchg();
    sh4_set_fr(15, s15);
    sh4_set_fr(14, s14);
    sh4_set_fr(13, s13);
    sh4_set_fr(12, s12);
}
