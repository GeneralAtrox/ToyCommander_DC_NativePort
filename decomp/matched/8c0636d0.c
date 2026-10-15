#include "tc_rt.h"

f32 fn_8c0636d0(void)
{
    TcArgs args = {0};
    f32 x = tc_callf(0x8c061208u, &args);
    return sh4_fsrra(x);
}
