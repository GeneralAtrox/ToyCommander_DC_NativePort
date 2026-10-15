#include "tc_rt.h"

void fn_8c0615a0(void)
{
    /* frchg: fr0-fr15 now alias the back bank xf0-xf15 until the frchg in the delay slot */
    sh4_set_xf(11, sh4_xf(6));
    sh4_set_xf(7, sh4_xf(2));
    sh4_set_xf(3, sh4_xf(1));
    sh4_set_xf(6, sh4_xf(9));
    sh4_set_xf(2, sh4_xf(8));
    sh4_set_xf(1, sh4_xf(4));
    sh4_set_xf(9, sh4_xf(11));
    sh4_set_xf(8, sh4_xf(7));
    sh4_set_xf(4, sh4_xf(3));
    sh4_set_xf(11, 0.0f);
    sh4_set_xf(7, 0.0f);
    sh4_set_xf(3, 0.0f);
}
