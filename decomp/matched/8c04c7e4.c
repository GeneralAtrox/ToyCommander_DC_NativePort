#include "tc_rt.h"

f32 fn_8c04c7e4(void)
{
    TcArgs args = {0};
    f32 fr4;

    fr4 = 1.0f;
    fr4 = -fr4;
    args.fr[0] = fr4;
    return tc_callf(0x8c04c7dau, &args);
}
