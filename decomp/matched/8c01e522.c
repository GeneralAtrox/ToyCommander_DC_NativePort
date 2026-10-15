#include "tc_rt.h"

u32 fn_8c01e522(u32 param_r4)
{
    TcArgs first_args = {{param_r4, 0, 0, 0}, {0}};
    u32 first_result = tc_call(0x8c01ca2c, &first_args);
    TcArgs second_args = {{first_result, 0, 0, 0}, {0}};
    (void)tc_call(0x8c02105e, &second_args);
    return 0;
}
