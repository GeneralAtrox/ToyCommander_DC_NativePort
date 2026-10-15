#include "tc_rt.h"

void fn_8c0635ca(void)
{
    f32 one = 1.0f;
    f32 d14 = sh4_fr(14);
    f32 d13 = sh4_fr(13);
    f32 d12 = sh4_fr(12);

    sh4_set_fr(14, one / d14);
    sh4_set_fr(13, one / d13);
    sh4_set_fr(12, one / d12);
}
