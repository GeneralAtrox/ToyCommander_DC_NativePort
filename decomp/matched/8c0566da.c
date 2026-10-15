#include "tc_rt.h"

void fn_8c0566da(u32 param_1)
{
    TcArgs args = {{0x8c0a784cu, param_1}, {0}};

    tc_call(0x8c06ea36u, &args);
    return;
}
