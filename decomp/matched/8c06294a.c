#include "tc_rt.h"

f32 fn_8c06294a(void)
{
    TcArgs args = {0};
    f32 fr4;

    fr4 = tc_callf(0x8c0612e4u, &args);
    fr4 = sh4_fsrra(fr4);
    return fr4;
}
