#include "tc_rt.h"

void fn_8c061560(void)
{
    u32 sp = 0x8cffe000u;
    u32 p;
    u32 a;

    sh4_fschg();
    p = rd32(0x8c0a84b0u);
    wrf32(sp - 8u, sh4_fr(12));
    wrf32(sp - 4u, sh4_fr(13));
    wrf32(sp - 16u, sh4_fr(14));
    wrf32(sp - 12u, sh4_fr(15));

    sh4_set_fr(14, rdf32(p + 0u));
    sh4_set_fr(15, rdf32(p + 4u));
    sh4_set_fr(12, rdf32(p + 8u));
    sh4_set_fr(13, rdf32(p + 12u));
    sh4_set_fr(10, rdf32(p + 16u));
    sh4_set_fr(11, rdf32(p + 20u));
    sh4_set_fr(8, rdf32(p + 24u));
    sh4_set_fr(9, rdf32(p + 28u));
    sh4_set_fr(6, rdf32(p + 32u));
    sh4_set_fr(7, rdf32(p + 36u));
    sh4_set_fr(4, rdf32(p + 40u));
    sh4_set_fr(5, rdf32(p + 44u));
    sh4_set_fr(2, rdf32(p + 48u));
    sh4_set_fr(3, rdf32(p + 52u));
    sh4_set_fr(0, rdf32(p + 56u));
    sh4_set_fr(1, rdf32(p + 60u));

    sh4_frchg();

    a = p + 64u;
    a -= 8u;
    wrf32(a, sh4_fr(0));
    wrf32(a + 4u, sh4_fr(1));
    a -= 8u;
    wrf32(a, sh4_fr(2));
    wrf32(a + 4u, sh4_fr(3));
    a -= 8u;
    wrf32(a, sh4_fr(4));
    wrf32(a + 4u, sh4_fr(5));
    a -= 8u;
    wrf32(a, sh4_fr(6));
    wrf32(a + 4u, sh4_fr(7));
    a -= 8u;
    wrf32(a, sh4_fr(8));
    wrf32(a + 4u, sh4_fr(9));
    a -= 8u;
    wrf32(a, sh4_fr(10));
    wrf32(a + 4u, sh4_fr(11));
    a -= 8u;
    wrf32(a, sh4_fr(12));
    wrf32(a + 4u, sh4_fr(13));
    a -= 8u;
    wrf32(a, sh4_fr(14));
    wrf32(a + 4u, sh4_fr(15));

    sh4_set_fr(14, rdf32(sp - 16u));
    sh4_set_fr(15, rdf32(sp - 12u));
    sh4_set_fr(12, rdf32(sp - 8u));
    sh4_set_fr(13, rdf32(sp - 4u));
    sh4_fschg();
}
