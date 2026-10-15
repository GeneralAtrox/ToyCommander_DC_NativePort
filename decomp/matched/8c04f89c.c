#include "tc_rt.h"

void fn_8c04f89c(u32 param_1, u32 param_2, u32 param_3)
{
    TcArgs args = {{param_1, param_2, param_3, 0}, {0}};

    tc_call(0x8c06edbc, &args);
}
