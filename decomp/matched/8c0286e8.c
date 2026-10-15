#include "tc_rt.h"

void fn_8c0286e8(void)
{
    TcArgs args = {0};

    args.r[0] = 0;
    (void)tc_call(0x8c053f54u, &args);
}
