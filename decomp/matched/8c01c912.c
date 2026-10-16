#include "tc_rt.h"

s32 fn_8c01c912(void)
{
    TcArgs args = {0};
    return (s32)tc_call(0x8c023602u, &args);
}
