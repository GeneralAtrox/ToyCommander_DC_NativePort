#include "tc_rt.h"

/* Adds the vector fr12..fr14 to the one in xf12..xf14 (64-bit pair moves under FPSCR.SZ = 1). */
void fn_8c061c00(void)
{
    sh4_fschg();
    sh4_set_fr(0, sh4_xf(12));
    sh4_set_fr(1, sh4_xf(13));
    sh4_set_fr(2, sh4_xf(14));
    sh4_set_fr(3, sh4_xf(15));
    sh4_fschg();
    sh4_set_fr(0, sh4_fr(0) + sh4_fr(12));
    sh4_set_fr(1, sh4_fr(1) + sh4_fr(13));
    sh4_set_fr(2, sh4_fr(2) + sh4_fr(14));
    sh4_fschg();
    sh4_set_xf(12, sh4_fr(0));
    sh4_set_xf(13, sh4_fr(1));
    sh4_set_xf(14, sh4_fr(2));
    sh4_set_xf(15, sh4_fr(3));
    sh4_fschg();
}
