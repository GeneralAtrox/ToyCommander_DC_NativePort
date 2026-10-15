#include "tc_rt.h"

void fn_8c056e26(u32 param_1)
{
    TcArgs args = {{param_1, 0, 0, 0}, {0, 0, 0, 0, 0, 0, 0, 0}, {param_1, param_1, 0, 0, 0, 0, 0, 0}};
    (void)tc_call(0x8c04c06c, &args);
}
